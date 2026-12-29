# Worked guide — GitHub Issues-style tracker
Read only after a genuine attempt. This is a hypothetical design exercise, not a description of GitHub's internal architecture. Numbers below are assumptions for interview reasoning, not measurements.

## 1. Establish scope and invariants
Actors: authenticated contributor, project maintainer, viewer, organization administrator. Ask whether projects may be public/private; who can write, assign, close and label; whether issue numbers are project-local and gaps allowed; which search filters are needed; whether notifications are essential; whether deletion or audit retention is mandated. Baseline: project-local stable issue numbers, create/read/edit/close/reopen, comments, labels, multiple assignees, recent list/filter, access checks on all operations. Defer full-text cross-project search, attachments, automation rules and external integrations until needed. Assume gaps allowed but no reuse; no guarantees on real-time order of independent writes. Read-your-writes for direct issue reads; list/search may be slightly stale if explicitly documented. Never leak private project content in results, notifications, counts or snippets. Define an issue's canonical identity as (project_id, number), or opaque issue_id mapped uniquely to that pair.

## 2. Workload estimates
Suppose 1M daily active users, 20 list/detail reads and 2 mutations/user/day. 20M reads/day / 86,400 = 231.5 average reads/s; 2M mutations/day = 23.1 writes/s. Assume 10× peak = 2,315 reads/s and 232 writes/s (hot projects may be much worse). At 4 KB average read payload, peak outgoing payload ~9.3 MB/s, ignoring protocol overhead. Assume 200k new issues/day at 2 KB each = 400 MB/day; 800k comments/day at 1 KB = 800 MB/day; 1M other mutation/audit records/day at 500 B = 500 MB/day. Raw new data ~1.7 GB/day, ~620.5 GB/year, before indexes, row overhead, backups or attachments. Three copies of raw data ~1.86 TB/year; index cost should be measured. Example SLO: 99.9% monthly availability and p95 direct read <200 ms, mutation <400 ms under target load. A 30-day month has 43.2 minutes error budget at 99.9%. Explicitly distinguish business latency target, measured baseline and estimates; load-test the peak and skew.

## 3. Baseline architecture
Clients -> authenticated API -> transactional relational database. Keep a modular service (project authorization, issue commands, queries, notifications) rather than prematurely distributing writes. A worker consumes durable outbox records for notifications/audit exports. Read replicas and caching only if measurements justify them. Database constraints enforce uniqueness and relationships. A stable project-level membership model centralizes access control; public read does not imply write. Use bounded request sizes, rate limits and cursor pagination.
Example interfaces:
- POST /projects/{p}/issues, body title/body, idempotency key; returns stable issue identity and version.
- GET /projects/{p}/issues?state=open&label=bug&cursor=...&limit=50.
- GET /projects/{p}/issues/{number}.
- PATCH issue with expected version (If-Match or explicit integer).
- POST issue comments with idempotency key.
Validate payloads, permission, limits and transitions on server. Return 403 or deliberately uniform 404 for unauthorized access according to policy; do not expose existence by inconsistent behavior.

## 4. Data model and access patterns
Example PostgreSQL-style schema (illustrative; users table omitted, migration details not exhaustive):
```sql
CREATE TABLE projects (
 id bigint PRIMARY KEY, visibility text NOT NULL, next_number bigint NOT NULL DEFAULT 1
);
CREATE TABLE membership (
 project_id bigint REFERENCES projects(id), user_id bigint, role text NOT NULL,
 PRIMARY KEY(project_id,user_id)
);
CREATE TABLE issues (
 id bigint GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
 project_id bigint NOT NULL REFERENCES projects(id), number bigint NOT NULL,
 author_id bigint NOT NULL, title text NOT NULL, body text NOT NULL,
 state text NOT NULL CHECK (state IN ('open','closed')),
 version bigint NOT NULL DEFAULT 1, created_at timestamptz NOT NULL,
 updated_at timestamptz NOT NULL, UNIQUE(project_id,number), UNIQUE(project_id,id)
);
CREATE TABLE comments (
 id bigint GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
 issue_id bigint NOT NULL REFERENCES issues(id), author_id bigint NOT NULL,
 body text NOT NULL, created_at timestamptz NOT NULL
);
CREATE TABLE labels (
 project_id bigint REFERENCES projects(id), id bigint, name text NOT NULL,
 PRIMARY KEY(project_id,id), UNIQUE(project_id,name)
);
CREATE TABLE issue_labels (
 project_id bigint, issue_id bigint, label_id bigint,
 PRIMARY KEY(project_id,issue_id,label_id),
 FOREIGN KEY(project_id,issue_id) REFERENCES issues(project_id,id),
 FOREIGN KEY(project_id,label_id) REFERENCES labels(project_id,id)
);
CREATE TABLE issue_assignees (
 issue_id bigint REFERENCES issues(id), user_id bigint,
 PRIMARY KEY(issue_id,user_id)
);
CREATE INDEX issue_list ON issues(project_id,state,updated_at DESC,id DESC);
CREATE INDEX issue_all ON issues(project_id,updated_at DESC,id DESC);
CREATE INDEX label_to_issue ON issue_labels(project_id,label_id,issue_id);
CREATE INDEX assigned_to ON issue_assignees(user_id,issue_id);
CREATE INDEX comment_list ON comments(issue_id,created_at,id);
```
Additional audit events (event_id, issue_id, actor_id, event_type, payload, occurred_at, issue_version), durable outbox (event_id, type, payload, published_at), and request deduplication (actor_id, project_id, operation, key, request_hash, result_id) with unique constraints and bounded retention. Decide whether assignees must be members and enforce policy transactionally; membership removal may require clearing or retaining historical assignment under an explicit rule. Cross-project label binding is forbidden by composite foreign keys.

Read patterns: exact number lookup by unique index; recent open issues by composite list index; label filters by bridge-table join; assigned-to-me by assignee index plus authorization; comments by issue/time; issue timeline by issue/version or event time. Label names are scoped to project. Avoid N+1 queries by batch-loading labels and assignees for the visible IDs. For label intersections use multiple EXISTS clauses or group by issue_id with HAVING count(distinct label_id)=number of requested labels. Do not accidentally require one bridge row to have multiple labels.

Example keyset query (after project authorization; first page omits cursor condition):
```sql
SELECT id,number,title,updated_at FROM issues
WHERE project_id=:p AND state='open'
  AND (updated_at,id) < (:cursor_time,:cursor_id)
ORDER BY updated_at DESC,id DESC LIMIT 51;
```
Return 50 and use the final returned row as cursor. Composite index supports filtering and order; typical B-tree seek O(log N) plus page size for this simple query, but join/filter cost depends on selectivity and planner. OFFSET can scan/discard O(offset) rows. Since updated_at changes during traversal, live pages can skip or duplicate items; client dedup or immutable snapshot with explicit semantics if necessary.

## 5. Command correctness
Creation: authenticate; begin transaction; verify permission, lock membership row if revocation must serialize with writes; reserve dedup key and check same payload hash; allocate number with UPDATE projects SET next_number=next_number+1 WHERE id=:p RETURNING next_number-1; insert issue, audit event, outbox and result mapping in same transaction; commit before acknowledging. A concurrent duplicate key must wait/re-read committed result, not create another issue. Key reuse with different payload is a conflict. Number allocation serializes per project; do not use SELECT MAX(number)+1 outside a serializing transaction. Preserve number identity even if issue deleted.
Editing: UPDATE issues SET title=:title, version=version+1, updated_at=now() WHERE id=:id AND project_id=:p AND version=:expected RETURNING version. Zero rows means stale version or missing issue; recheck policy before responding. Commit audit/outbox together. Close/reopen is a state transition, not a new issue. Define whether comments bump issue version or only activity timestamp; avoid needless conflicts while maintaining chosen timeline semantics. Concurrent labels use unique bridge keys and INSERT ON CONFLICT DO NOTHING when add is idempotent. Removal and add ordering must be defined; no lost update from rewriting an entire stale label set.
Permission revocation: authorization must cover exact project and operation; serialize grant/revoke with writes if strong revocation desired, via locks on a shared authorization row in consistent order. Already in-flight reads may have started before revocation; specify the boundary. Never serve cached private data based only on old permission.

## 6. Failure/race cases and observability
- Crash after commit, before response: retry same key returns original identity, no duplicate. Crash before commit rolls back all state.
- Outbox publisher crashes after sending: delivery is at-least-once; consumer dedup by event_id or (recipient,event_id), not promise end-to-end exactly-once. Use leases/retry/backoff, dead-letter inspection and lag metrics.
- Concurrent edits: reject stale expected version, provide current version for user reconciliation. Two independent fields can use field-level operations if desired, at added complexity.
- Database primary failover: define durability and RPO/RTO; async replicas may lose acknowledged commits under failover; if zero acknowledged loss is mandatory choose synchronous quorum policy and accept latency/availability tradeoff.
- Read replica lag: direct read after successful mutation can hit primary or wait for replication token; lists may use replica if permitted.
- Hot project: rate limit per actor/project, separate read scaling from serialized issue-number allocation, inspect transaction lock wait and queue depth.
- Index lag/permission: treat index as candidate IDs, recheck current permissions against authoritative data before display, including snippets, totals and notification recipients. Remove deleted records via versioned tombstones.
Metrics: p50/p95/p99 latency by endpoint, error rate, DB connections/lock wait, rows examined/returned, replica lag, outbox age and retries, search indexing delay, rejected versions, authorization denial. Trace correlation IDs, avoid sensitive bodies in logs. Test concurrent create same idempotency key, number uniqueness, simultaneous edits, revoked access, private search leakage, stale cursor, duplicate outbox event and recovery after worker crash. Backups must be restored in drills, not merely created.

## 7. Progressive interviewer challenges (reveal sequentially in a mock)
A. One project gets 1,000 creates/s. If project counter lock is held 5 ms, theoretical serialized throughput ~200/s; queued requests grow at ~800/s ignoring other work. Options: allocate number blocks per worker (allows gaps and order differences), move allocation to dedicated sequencer, or relax per-project numbering to opaque IDs. Blocks of 100 reduce steady allocations to ~10/s; crash wastes unused numbers. If strictly commit-ordered consecutive numbers required, explain serialization ceiling and batching/queue tradeoffs instead of claiming unlimited throughput.

B. Add arbitrary label conjunction, text search and cross-project filters. Start with indexed SQL for exact predicates and full-text index if adequate. At 10M issues, if one popular label matches 30%, scanning 3M candidates for every request is expensive. Measure selectivity, intersect smallest posting sets, bound page sizes; dedicated inverted index can reduce candidate work, but introduces lag, rebuilds and access-control concerns. Publish versioned outbox changes; backfill snapshot + replay newer events, make updates idempotent by issue version; handle delete and membership change. Do not trust search snippets from unauthorized results. Compare latency/freshness and capacity rather than naming a product.

C. Add watchers and notifications, with one issue having 100k watchers. Do not send within mutation transaction; save event and fan out asynchronously with paginated recipient jobs, rate limits, per-recipient dedup, preferences, permission recheck, retries. At 1,000 notifications/s a 100k fanout takes >=100 s excluding overhead. Decide digest/coalescing vs per-event notification based on requirements. Do not allow old payloads to reveal private content after revocation; link to reauthorized content rather than embed sensitive data.

D. Global growth and offline editing. Partition by project_id to colocate issue, labels and local transactions; map project to shard and migrate safely via fencing/routing versions. Hot project may need per-issue partitioning, which complicates numbering and cross-issue queries. Global search/assigned lists become derived views. Prefer one authoritative write region per project if conflict simplicity matters. For offline edits keep local operation IDs/expected versions; reject or merge explicitly based on field semantics, not silent last-writer-wins for destructive changes. Discuss regional latency, outage tradeoff and ownership failover.

## 8. Defensible architecture alternatives
1. Modular service + relational DB + outbox: simple transactions, joins, fewer components; tune indexes and connection pooling; bottleneck is DB contention and capacity. Good starting point.
2. Relational authority + specialized search/read projections + async workers: better flexible reads and fanout isolation, eventual consistency and operational burden. Add when workload evidence demands it.
3. Project-sharded service with independent project write authority: locality and horizontal scaling; cross-project queries and hot tenants more difficult, requires migration strategy and authorization across views.
Document store can store issue and small bounded label/assignee sets together, but unbounded comments as one document cause contention/growth; separate comment collection and transactional guarantees still needed. Event sourcing is another viable alternative if audit/replay are first-class, but projection lag, schema evolution, deletion and debugging are more complex. Do not choose technology without stating the workload and invariant it serves.

## 9. Follow-up questions
1. What operations must be synchronous and why?
2. Can two create retries generate different numbers? Show transaction boundaries.
3. How would you support issues matching all selected labels?
4. Why is (updated_at,id) a better cursor than timestamp alone? What can still go wrong?
5. A maintainer revokes access while a search response is generated. What guarantee do you offer?
6. How do you prevent a late indexing update resurrecting a deleted issue?
7. How would you backfill a new search index while writes continue?
8. What first measurement would justify sharding?
9. Which design decisions change if issue numbers must be gapless and commit-ordered?

## 10. Evaluation rubric
Score each dimension 0–5 only after evidence: 0 absent; 1 major gaps; 2 partial/needed major hints; 3 sound baseline with minor gaps; 4 well-justified and robust; 5 precise reasoning, explicit quantitative tradeoffs and adapts independently.
| Dimension | Evidence for strong performance |
|---|---|
| Requirements | scoped actors, functions, privacy, consistency and exclusions |
| Data model | project-scoped identity, relationship constraints, lifecycle, indexes |
| Architecture | end-to-end baseline flows, appropriate responsibilities |
| Algorithmic efficiency | keyset pagination, selective joins and bounded fanout |
| Scale | arithmetic, skew, bottleneck thresholds and sensible evolution |
| Correctness/reliability | idempotency, permissions, concurrency, failover and recovery |
| Tradeoffs | multiple defensible approaches and why one fits current needs |
| Adaptability/communication | revises assumptions, answers challenges, explains invariants |
Target >=32/40 and no dimension below 3 across three unseen mocks. This guided exercise alone does not qualify. After review, write one mistake, its cause, a corrected invariant and a specific next practice task. Optional weekly implementation: build concurrent issue creation and optimistic updates in a small database-backed service; test 100 parallel requests with duplicate keys and stale versions. Measure throughput/lock waits, not just pass/fail.
