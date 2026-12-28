# Library management — worked interview guide

**Read only after a genuine attempt.** This is one defensible design, not a mandatory stack. All scale and SLO figures below are hypothetical interview assumptions, not measured library statistics.

## 1. Clarify the problem before designing

Ask: physical copies or digital licenses? Are reservations for a title or a specific copy? Can a patron collect at any branch? Do queues honor request order? How long is a hold kept? Are loan limits, renewals, fees, and restricted users in scope? Can staff work offline? Must search results be exact at read time? What counts as a successful checkout?

For this baseline: physical books, multiple copies per edition, a patron can reserve an edition for pickup at one branch. Holds are FIFO within that branch/edition, expire after 72 hours, and exclude other users from that assigned copy. Staff can check out and return via a barcode, patrons can view loans and holds. A central service is authoritative; exclude payments, e-books, interbranch transfer and offline checkouts initially. Renewals allowed only when no eligible waiting request and policy permits. Search may be seconds stale, but checkout cannot double-loan or bypass an active hold. Aim for p95 300 ms browse, 500 ms successful checkout under normal load, 99.9% service availability (roughly 43 minutes/month assuming a 30-day month); prioritize correctness when storage is unavailable. Validate policies rather than invent silently.

## 2. Estimates and access patterns

Assume 100 branches, 200,000 active patrons, 1 million physical copies, 300,000 editions. 40,000 daily patrons × 10 searches = 400,000 searches/day ≈ 4.6/s average; 20× peak ≈ 93/s. 60,000 daily circulation actions / 86,400 ≈ 0.69/s average; 20× peak ≈ 14/s. At 5 KB per search response, peak browse egress ≈ 0.47 MB/s; 400,000 × 5 KB ≈ 2 GB/day, decimal units. A catalog row averaging 1 KB gives 300 MB; copies × 200 bytes ≈ 200 MB; circulation audit records at 500 bytes × 60,000 × 365 ≈ 10.95 GB/year before indexes, replication and backups. Estimate index/row overhead with measured data, not a fabricated multiplier. At these rates one well-sized relational primary is a reasonable baseline, subject to load tests. Peak contention on a popular edition is more important than average write QPS.

Access patterns: keyword/title/author search with stable pagination; availability by edition and branch; scan copy barcode (unique exact lookup); list current loans by patron; list pending holds in request order; expire assigned holds by deadline; staff audit by copy/time. Read-heavy discovery tolerates modest staleness; circulation and hold allocation require authoritative reads.

## 3. Model and invariants

Separate work (abstract title) from edition (ISBN/format/language) from copy (barcode and branch). ISBN is not a physical copy identifier and may be missing. A loan records patron, copy, due date and returned_at. A hold records patron, edition, pickup branch, sequence and optional assigned copy; statuses WAITING, READY, FULFILLED, CANCELLED, EXPIRED. Copy status AVAILABLE, ON_LOAN, HELD, LOST, MAINTENANCE. Branch, patron, policy, audit event, request dedupe and outbox are distinct entities.

Core invariants:
- At most one active loan per copy; a ready hold and an active loan never coexist for the same copy.
- At most one ready hold per copy; active duplicate holds for a patron/edition/branch are forbidden by this assumed policy.
- Hold assignment preserves FIFO among eligible waiting requests at that branch. Sequence is server-assigned under the per-pool lock; clock ties cannot reorder it.
- Copy state and related loan/hold transition atomically. Catalog availability is only a derived projection.
- Loan limits checked against authoritative state and serialized per patron; policy can be versioned.
- Every state-changing API has an idempotency key scoped to actor and operation; retry returns the stored result for the same payload, mismatched payload rejected.

Example PostgreSQL-flavored schema (illustrative; add foreign keys to branch/patron and state constraints appropriate to the policy):

```sql
CREATE TABLE edition (
 id bigint PRIMARY KEY, work_id bigint NOT NULL,
 isbn text, title text NOT NULL, author text
);
CREATE TABLE copy (
 id bigint PRIMARY KEY, barcode text UNIQUE NOT NULL,
 edition_id bigint NOT NULL REFERENCES edition(id),
 branch_id bigint NOT NULL, status text NOT NULL
);
CREATE TABLE loan (
 id bigint PRIMARY KEY, copy_id bigint NOT NULL REFERENCES copy(id),
 patron_id bigint NOT NULL, due_at timestamptz NOT NULL,
 returned_at timestamptz
);
CREATE UNIQUE INDEX one_open_loan ON loan(copy_id)
 WHERE returned_at IS NULL;
CREATE INDEX patron_open_loans ON loan(patron_id, due_at)
 WHERE returned_at IS NULL;
CREATE TABLE hold (
 id bigint PRIMARY KEY, edition_id bigint NOT NULL REFERENCES edition(id),
 branch_id bigint NOT NULL, patron_id bigint NOT NULL,
 seq bigint NOT NULL, status text NOT NULL,
 assigned_copy_id bigint REFERENCES copy(id), expires_at timestamptz,
 UNIQUE (edition_id, branch_id, seq)
);
CREATE UNIQUE INDEX one_ready_hold ON hold(assigned_copy_id)
 WHERE status='READY';
CREATE UNIQUE INDEX one_active_request ON hold(patron_id,edition_id,branch_id)
 WHERE status IN ('WAITING','READY');
CREATE INDEX queue_order ON hold(edition_id,branch_id,seq)
 WHERE status='WAITING';
CREATE INDEX available_copies ON copy(edition_id,branch_id,id)
 WHERE status='AVAILABLE';
CREATE INDEX hold_expiry ON hold(expires_at) WHERE status='READY';
```

Add a pool row keyed by (edition_id, branch_id) to serialize stock/hold decisions and generate a monotonic sequence. A ready-hold CHECK requires non-null assigned_copy_id and expires_at. Partial unique indexes enforce uniqueness within a table, not the cross-table exclusion; enforce that through transactions and centralized mutation logic (or a unified occupancy table). Indexes cost write work and disk; match the query predicates rather than indexing everything.

```sql
-- Stable queue-head selection while holding the corresponding pool lock:
SELECT id,patron_id FROM hold
 WHERE edition_id=$1 AND branch_id=$2 AND status='WAITING'
 ORDER BY seq LIMIT 1 FOR UPDATE;
-- Exact availability count (search may use a stale projection instead):
SELECT count(*) FROM copy
 WHERE edition_id=$1 AND branch_id=$2 AND status='AVAILABLE';
-- Patron dashboard:
SELECT id,copy_id,due_at FROM loan
 WHERE patron_id=$1 AND returned_at IS NULL ORDER BY due_at,id;
```

B-tree lookup is approximately O(log N + k) for k returned rows; counting all matching copies still scans those index entries. Search substring queries may need full-text/token indexing rather than an ordinary B-tree. Keyset pagination by stable sort key and id avoids deep OFFSET scanning; explain that concurrent changes can still shift results unless snapshot semantics are required.

## 4. Baseline architecture and API

Patron app / staff terminal -> authenticated HTTP application -> relational primary. The app has catalog, circulation, and hold modules, not necessarily separate services. A background worker handles hold expiry, notifications and projection refresh. Read replicas or a cache are optional only after measurement. A transactional outbox records events in the same commit as the authoritative mutation; a worker delivers at least once, with event-ID dedupe.

API examples: GET /editions?q=&cursor=; GET /editions/{id}/availability?branch=; GET /me/loans; POST /holds {edition,branch}; POST /checkouts {barcode,patron}; POST /returns {barcode}; POST /loans/{id}/renew; DELETE /holds/{id}. Validate staff permissions and patron identity, apply quotas, return explicit unavailable/conflict errors, and use request IDs for mutations. Do not expose patron borrowing history to other patrons. Limit retention and access to audit data according to policy. Rate-limit abusive search/hold requests.

Checkout:
1. Begin transaction, get/claim idempotency record. Read immutable copy metadata; lock its pool, then lock patron, then copy, following a consistent global ordering across checkout/return/renewal/expiry. Re-read state.
2. Verify patron eligibility, loan count, and copy availability or ready hold owned by that patron and still valid. Process expired holds according to the same allocation policy; if another eligible waiting patron must receive the copy, reject walk-in checkout. Do not use stale search state.
3. Insert loan, mark copy ON_LOAN, fulfill matching ready hold, write audit/outbox and dedupe result, commit. Unique index is a backstop. On duplicate request return the prior result without creating another loan.

Return: transaction locks relevant pool, patron if needed, and copy in same order. Mark open loan returned once. Select FIFO eligible waiter under pool lock, skipping only documented ineligible/cancelled requests; if found mark hold READY and copy HELD with expiry; else mark AVAILABLE. Outbox sends notice after commit. Hold creation under same pool lock may immediately assign an available copy or enqueue. Expiry worker rechecks READY, deadline and ownership under lock; release/reassign atomically, with repeated jobs harmless. Renewal checks competing waiting demand and policy under same locks. Use database time for expiry, not client clocks.

If a return and checkout cross, locking serializes their view. If two branches lend to the same patron at the limit, the patron lock serializes count checks. If a workflow touches multiple pools or patrons, sort identifiers consistently or avoid multi-pool transaction; retry deadlock/serialization errors with bounded backoff. For FIFO, do not blindly use SKIP LOCKED on the head waiter; it can reorder. Worker partitioning across pools is safe if each pool still serializes its queue.

## 5. Failure and operational reasoning

- Timeout after commit: same idempotency key returns recorded outcome. If client resubmits with a new key, the state machine still prevents a duplicate active loan, but the user may see a conflict.
- Crash before commit: transaction rolls back; no notification sent. Crash after commit before sending: outbox replays.
- Notification duplicate: stable event ID; a third-party delivery without idempotency cannot guarantee exactly once, so design messages to tolerate duplicates.
- Expiry vs checkout at deadline: evaluate current database time while holding lock; define checkout at/after expiry as invalid for that hold. Expiry worker delay must not extend the entitlement silently.
- Popular edition: measure pool-lock wait, transaction duration, queue age, conflict rate and p95 latency. Avoid network calls within transactions. Never optimize by sacrificing uniqueness/FIFO without explicit policy.
- Primary unavailable: browse stale catalog if clearly labeled; refuse authoritative writes or use the explicit offline design below. Restore from backups, test recovery, and reconcile projections from authoritative events.
- Monitor checkout successes, dedupe hits, deadlocks, replication lag, outbox age, hold expiry lag, stale-search rate, and invariant checks. Test simultaneous checkout of one copy, simultaneous last eligible patron slot, duplicate returns, hold expiration vs checkout, process crash after commit, and projection rebuild. Test restore/RPO/RTO with the operator.

## 6. Progressive constraints — reveal sequentially in a mock

### A: Search traffic grows 100×
At the earlier peak 93/s -> 9,300/s, ~46.5 MB/s responses at 5 KB. Measure query plans; split discovery traffic to a read model/search index, cache hot catalog metadata and use short TTL/versioned availability projections. Search response may say availability subject to confirmation. Keep checkout authoritative. Compare full-text database indexing (simpler) with separate inverted index (better ranking/scale, extra operational cost). Reindex from snapshot plus ordered changes, monitor lag, handle deletions. Do not dual-write without recovery.

### B: Interbranch pickup and a global hold queue
Model transfer as a state with source/destination, custody, tracking and deadline; copy IN_TRANSIT is not lendable. Clarify fairness across branches, transfer cost, ETA, and whether local supply can satisfy requests preferentially. One global edition coordinator simplifies strict FIFO but may hotspot; per-branch queues scale and reduce shipping but do not preserve strict global FIFO. A transfer reservation should prevent source reassignment, and destination receipt must be idempotent. Use a global per-edition authority or explicit policy permitting eventual matching; avoid distributed locks without fencing. Explain how missed shipments are reconciled.

### C: Branches lose connectivity for a day
Options: read-only while offline (strongest correctness); offline checkout only for copies preallocated to that branch under a lease/fence, with limited patron policy enforcement; or accept tentative transactions with conflict resolution (weaker guarantees). A copy cannot simultaneously be globally allocatable and offline lendable. If a lease can expire while a terminal is disconnected, do not issue conflicting authority without reconciliation/fencing; physical custody and business rules matter. Store durable local operations with unique IDs, sync idempotently, surface conflicts to staff. A global loan limit cannot be guaranteed across independent offline branches unless quota rights are partitioned; state the tradeoff.

### D: Digital licenses and renewals added
Physical copies are individually tracked; digital concurrent-seat licenses may be pooled. Model entitlement/seat count, expiry, and provider callback IDs. A transaction or conditional decrement must not allow seats below zero. Provider timeout requires a pending state and reconciliation, not immediate success. Queue policies may differ by format; renewals require checking waiters and license rights. Avoid forcing the physical barcode model onto digital licenses.

## 7. Alternatives and when to choose them

- Relational modular monolith: low workload, joins and constraints, simple operations. Single primary/lock hotspots eventually matter.
- Per-edition or per-branch aggregate with an event log and materialized views: traceable transitions and replay, natural serialization by aggregate. Cross-aggregate patron limits/transfer guarantees require coordination or redesigned policy; replay/versioning and projections add complexity.
- Sharded circulation service by edition or geography: higher throughput and locality; cross-shard operations and global queues are expensive. Route each copy to a single owner, use explicit authority and idempotent transfer workflow. Don't shard prematurely.

For in-memory queue modeling, a deque has O(1) end operations but arbitrary cancellation is O(n) unless indexed or lazily tombstoned; durable SQL queue indexed by pool/sequence handles recovery and selective cancellation. Hash maps provide exact barcode lookup but don't replace persistent uniqueness; sorted indexes support ranges. Explain these tradeoffs from access patterns rather than reciting product names.

## 8. Interviewer follow-ups (one at a time)

1. Is ISBN a sufficient identifier for every checkout? Why?
2. Two staff scan the last copy at once; walk through both requests.
3. A patron has a loan limit of five and two branches check out simultaneously while four are active. What enforces it?
4. A hold expires while the intended patron checks out. What exact rule decides?
5. The return request times out after commit; how does retry behave?
6. Search says available while checkout says unavailable. What should the UI promise?
7. What breaks when FIFO becomes global and copies move between branches?
8. What guarantees can you keep during a network partition?
9. Which metric and estimate would justify a separate search service?

Optional subsystem this week: implement an in-memory or SQLite circulation state machine with FIFO holds, expiry, idempotency, and concurrent checkout tests; explicitly document the difference between a local lock and multi-process/database isolation. Not mandatory.

## 9. Evaluation rubric

Score each dimension from 0 to 5 only after observed work: 0 absent/incorrect; 1 major gaps; 2 partial with heavy guidance; 3 coherent baseline with minor gaps; 4 sound, justified and adaptable; 5 rigorous, tested reasoning that anticipates relevant limitations without overengineering.

| Dimension | Evidence for 3 | Evidence for 5 |
|---|---|---|
| Requirements | scope and guarantees explicit | resolves ambiguous policies and prioritizes conflicting guarantees |
| Data model | edition/copy/loan/hold separation and keys | constraints, lifecycle, indexes and audit/privacy justified |
| Architecture | simple end-to-end flows | clear boundaries, derived views and recovery |
| Algorithmic efficiency | chooses structures for access patterns | quantifies alternatives and invariants |
| Scale | units, average and peak estimates | identifies contention and validates scaling threshold |
| Correctness/reliability | prevents double loans and handles retries | handles expiry, races, failure and recovery with tests |
| Tradeoffs | compares two feasible designs | explains conditions under which decision reverses |
| Adaptability/communication | responds coherently to one changed constraint | independently revises design and explains losses/gains |

Target >=32/40 with all categories >=3 across three unseen mocks; no score assumed today. After review write a specific mistake, its evidence, and a targeted next practice. An interviewer should score the candidate's reasoning, not whether they match this particular architecture.
