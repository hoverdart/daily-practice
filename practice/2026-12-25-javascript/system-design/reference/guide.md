# Ticket reservation — worked reference (spoilers)

Read only after a genuine attempt. This is one defensible design, not a required technology stack. All numbers below are hypothetical interview assumptions, not real event statistics. Friday mock: 10 minutes scope, 10 estimates/model, 20 baseline, 15 evolving constraints, 5 reflection; extend by 15 minutes for deeper challenges.

## 1. Requirements and assumptions
Ask: assigned seats or general admission? Can users buy multiple seats atomically? Is a hold guaranteed and for how long? Is price frozen? How do cancellations, refunds, ticket transfer and accessibility work? Is fairness by arrival, lottery, or another policy? Can payment complete after a hold expires? Are events geographically distributed? What are the load and availability goals?
Baseline: assigned seats, groups of 1–6, one event per order, 5-minute server-clock holds, frozen quote while held, purchase confirmation only after payment and durable inventory assignment. Browse may be stale, reservation may not oversell. Exclude resale and cross-event carts initially. Authenticated purchase/hold, public browse, organizers manage events with scoped authorization. Targets to negotiate: p95 browse <300 ms, admitted hold <500 ms excluding waiting room; no duplicate confirmed ticket per event-seat; payment confirmation may be asynchronous. Fail closed on uncertain inventory.

## 2. Quantitative sizing
Assume 100 events/day × 10,000 seats = 1M new seat rows/day. At 150 bytes logical row payload, 150 MB/day or 54.75 GB/year before indexes, MVCC, replication, orders and logs. Three replicas and an assumed 2x row+index factor imply about 328.5 GB/year for this table alone. A hot sale gets 120,000 visitors in 60 seconds = 2,000 arrivals/s. If each issues 4 reads and 1 hold attempt during that period, mean 8,000 reads/s and 2,000 hold attempts/s (bursts can be much higher). At 8 KB per read, 64 MB/s egress for that event before compression. If admitted successful holds average 3 seats and 10/s, up to 9,000 seats could be tied up for 300 seconds without checkout/expiry; actual hold admission must reflect available inventory and measured durations. Little's law estimates occupancy under steady state, not transient sellouts. A 10k-seat event cannot sustain successful sales forever: sellout makes hold attempts mostly failures. Measure contention and queue delay rather than equating arrivals with completed transactions.

## 3. Data model and access
Event(event_id PK, venue_id, start_time, sale_start, status).
Seat(event_id, seat_id, section, row_label, position, status, hold_id nullable, hold_expires_at nullable, order_id nullable, version, price_cents; PK(event_id,seat_id)).
Hold(hold_id PK, event_id, user_id, status, expires_at, quote_total_cents, created_at).
HoldSeat(hold_id, event_id, seat_id, quoted_price_cents; PK(hold_id,seat_id); FK to Seat and Hold).
Order(order_id PK, hold_id UNIQUE, user_id, status, amount_cents, currency, provider_payment_id UNIQUE nullable).
Ticket(event_id, seat_id, order_id, ticket_id UNIQUE; PK(event_id,seat_id)).
Request(user_id, operation, idem_key, request_hash, result_id, status; PK(user_id,operation,idem_key)).
Outbox(id PK, aggregate_id, kind, payload, delivered_at).
Use foreign keys and status checks; all quantities in integer cents and time in UTC. Ensure hold-seat event matches hold event (composite FK or validated transaction). Ticket key enforces at most one active confirmed assignment in this baseline (refund does not release a seat unless explicitly modeled).
Indexes: event(start_time,event_id) for paginated browse; seat(event_id,section,status,seat_id) for candidate lists; hold(status,expires_at) for cleanup; order(user_id,created_at) if created_at is added for history. Every index increases write cost. Seats are keyed by event, not globally unique position. Access patterns: read event and layout (high fanout), list approximate availability, claim exact seats, read owned hold, finalize, expire, read order, scan organizer sales. Never rely on a display cache for purchase truth.

Example SQL (illustrative relational dialect):
```sql
SELECT seat_id, row_label, position, price_cents
FROM seat WHERE event_id = :event AND section = :section
  AND status = 'available' ORDER BY row_label, position LIMIT 100;
```
This display query may temporarily omit expired-but-not-cleaned holds. Authoritative claim checks expiry inside a transaction. For adjacent-seat discovery, index event/section/row/position and scan runs of candidate positions; do not cross aisles (model adjacency explicitly). Scan O(S) per section worst case, or maintain a free-interval index if measurements warrant it; revalidate exact seats at claim time.

## 4. Baseline and contracts
Browser -> load-balanced stateless application -> authoritative transactional database; background expiry and payment reconciliation; payment provider; transactional outbox -> notification worker. Start with one write primary, backups, and monitored connection pools. Separate public event browsing from authenticated mutation. Static venue layouts can be served separately. Example API:
- GET /events?cursor=...; GET /events/{id}/seats?section=...
- POST /holds {event_id,seat_ids}; idempotency key; 201 with hold ID, server deadline, price; 409 on unavailable seats; reject duplicates in seat list.
- GET /holds/{id}; POST /holds/{id}/checkout; returns pending or confirmed status and order ID; ownership checked.
- GET /orders/{id}; POST provider webhook (verify signature, dedupe event and payment identifiers).
Use stable request hashes; reusing a key with different parameters is conflict. Never store raw payment credentials.

Hold transaction: reserve request-key record (unique; concurrent retry waits or returns pending), lock requested seat rows in sorted ID order, verify all exist and are available or expired under authoritative time. If an old hold is expired, reclamation must respect its order/payment state: use the conservative baseline below and only reclaim after terminal expiry is recorded, or acquire related hold locks in a globally consistent order. Simpler first version: only claim rows explicitly marked available; cleanup handles expiry. Create hold, assign every seat and frozen quote, store response and outbox event, commit. On any unavailable seat roll back the whole group. Never hold a DB lock across a payment network call.
```sql
BEGIN;
SELECT seat_id,status,hold_id FROM seat
 WHERE event_id=:event AND seat_id IN (...) ORDER BY seat_id FOR UPDATE;
-- validate exact row count, available status, sale eligibility and quote
UPDATE seat SET status='held', hold_id=:hold, hold_expires_at=:deadline,
 version=version+1 WHERE event_id=:event AND seat_id IN (...);
-- insert hold/hold_seat and request result in same transaction
COMMIT;
```
Alternative optimistic claim: conditional updates WHERE status='available' AND version=:expected, require all rows affected in the same transaction; retry conflicts with bounded backoff. Locking is easier to reason about; optimistic writes may be cheaper with low conflict but retries amplify hot-event load.

## 5. Payment and expiry correctness
State machine: ACTIVE -> CHECKOUT_PENDING -> CONFIRMED; ACTIVE -> EXPIRED; CHECKOUT_PENDING -> CONFIRMED or FAILED/EXPIRED after provider resolution. Checkout transaction locks the hold first, validates deadline, locks its seats in order, creates unique order and records a durable payment command with provider idempotency key. Hold moves to CHECKOUT_PENDING before releasing locks. Provider authorization/capture occurs outside DB. While pending, do not release seats simply because the original deadline passes. Reconcile using provider status; apply a bounded checkout deadline and cancel/void when possible; if outcome unknown quarantine inventory and alert, rather than oversell. Once definitive capture succeeds, a transaction locks hold and seats, checks ownership, creates unique tickets, marks seats sold/order confirmed, inserts outbox records. If provider definitively fails or confirms cancellation, expire/release only seats still owned by that hold. If a late capture contradicts a terminal cancel, initiate idempotent refund and incident review; no ticket confirmation on a reallocated seat. A provider capable of separate authorization and capture can reduce charged-without-ticket cases, but still needs reconciliation for capture ambiguity. The database and payment network do not share a transaction.

Expiry worker selects due ACTIVE holds using index, locks hold first then seats in ascending order, rechecks status/time, marks expired and clears matching seat ownership in one transaction. Checkout versus expiry serializes on the hold row; deadline validity is checked after lock acquisition using current authoritative server time (beware SQL transaction-start timestamps). No queue delay should silently extend active holds. Repeated worker deliveries safe. Cleanup lag reduces availability but not correctness. All flows use the same lock order for existing holds; a new hold only locks available seats, no existing hold locks. Retry deadlocks and serialization failures with capped jitter.

Invariants: each seat has at most one owner; one ticket per event-seat; hold groups commit all-or-none; confirmed orders reference captured payments; no double capture per order; no silent loss of acknowledged durable purchase. Idempotency is scoped to authenticated actor and operation, not a global client-supplied ID. Exactly-once business effects come from state transitions, uniqueness, deduplication and reconciliation, not promises of exactly-once transport.

## 6. Failures and tests
Two buyers race for last seat: one transaction commits, other observes held status. Two overlapping groups lock in consistent order, one may fail atomically. Lost hold response: retry same key obtains original result, not another hold. Worker dies after provider capture: reconciliation queries provider by durable order key, completes transaction. Duplicate/out-of-order webhook: verify signatures, persist event IDs and use monotonic state transitions plus provider query when ambiguous. DB primary unavailable: reject or queue new mutation requests rather than accept divergent writes; browse can degrade to stale display. Failover requires fencing old primary, durability policy and tested restore; async replicas may lose acknowledged writes, so specify RPO and use synchronous replication where required. Outbox delivery can duplicate messages; consumer dedupes. Security: rate-limit abuse, enforce per-user ticket limits transactionally, audit staff actions, protect personal data, avoid payment details in logs. Test with simultaneous claims using barriers, fake clock for expiry boundaries, forced crash after each durable step, replayed requests, duplicate callbacks, failover and restore drills. Track oversell invariant violations (target zero), lock wait p95, conflict rates, hold expiry lag, payment pending age, capture/refund mismatch, waiting-room duration and admitted throughput. Do not claim performance without measurement.

## 7. Progressive interviewer changes (reveal one at a time)
A. 120k simultaneous visitors. Separate static reads and approximate inventory cache, apply admission tokens with bounded lifetime, queue users by declared fairness policy, enforce limits server-side, reject abusive requests. Estimate admitted rate from measured write throughput and peak lock contention; show queue position as approximate. A queue protects capacity but does not itself guarantee inventory correctness.
B. General admission replaces seats. Store event/tier available and held counts, use atomic conditional decrement WHERE available >= qty, durable hold rows and transactional release. One tier row becomes hot; escrow partitioned capacity into buckets if needed, preserving total allocation and rebalancing. Compare stranded inventory vs throughput. For adjacent assigned seats, use row runs or candidate index, lock/revalidate group.
C. Payment provider is slow/unavailable for 15 min. Do not keep all active holds forever; pause new checkout admission, limit pending inventory, reconcile and void unknown payments conservatively, communicate pending status. Define SLA and fallback. Never release potentially captured inventory without a resolution or explicit refund strategy.
D. Global sales with regional failures. Route each event to one authoritative region or consensus-backed inventory partition. Read replicas and local browse cache are safe for display; writes go to owner. Failover only with fenced ownership and durable committed state. Cross-region latency vs strong consistency; no active-active last-writer-wins inventory. If event partition becomes hot, partition by section only when group constraints fit one partition; cross-section groups require coordination or a changed product contract.

## 8. Alternatives and tradeoffs
Relational transactions: simple authoritative constraints and group atomicity, hot locks and failover cost. Conditional KV per seat: fast point operations, but atomic multi-seat claims require transactions/coordinator and expiry/ownership metadata. Per-event serialized command processor: deterministic order and explicit admission, append log plus snapshots and fencing; throughput limited by one partition, failover/replay and payment side effects remain complex. Use the baseline until observed bottlenecks justify a switch. Cache-only locking without durable fencing is not enough. Explain what guarantee you weaken when you choose availability during a partition.

## 9. Interview follow-ups
1. What is your precise definition of sold, held and available?
2. What happens if two groups overlap on one seat?
3. How do you know your capacity estimate reflects a launch burst?
4. Which query is hot and which index helps it? What is its write cost?
5. A user's payment succeeds but your server dies. Walk each recovery step.
6. The expiry worker is ten minutes late. Which guarantees change?
7. How would you implement fair admission and distinguish a retry from a new request?
8. How would you redesign for general admission or multi-region operation? Which guarantee is hardest?
9. What evidence would make you abandon the current architecture?

## 10. Scoring rubric (0–5 per dimension)
Common anchors: 0 absent; 1 names concepts but cannot explain; 2 partial with major gaps; 3 coherent baseline and reasonable constraints; 4 explicitly handles failure/scale and justifies choices; 5 rigorous quantitative reasoning and adapts under pressure without breaking invariants. Score only observed evidence.
| Dimension | Evidence for 3 | Evidence for 5 |
|---|---|---|
| Requirements | clear scope and goals | prioritizes guarantees, ambiguity and revised goals |
| Data model | entities, keys, relationships | access-driven indexes, lifecycle and constraints |
| Architecture | complete baseline flows | precise ownership, failure boundaries, evolution |
| Algorithmic efficiency | reasonable operations and complexity | estimates contention, compares alternatives quantitatively |
| Scale | workload estimate | peak modeling, measured admission and partition tradeoffs |
| Correctness/reliability | atomic inventory and retry story | handles expiry/payment races, failover and reconciliation |
| Tradeoffs | at least two plausible designs | explicit costs and changed guarantees |
| Adaptability/communication | clear reasoning and responds to changes | revises design coherently and identifies uncertainty |
Total /40; long-term target >=32 with each >=3 across three unseen mocks. This curriculum mock is practice, not automatically an unseen qualifying score.

## Optional weekly implementation
Build a tiny in-memory seat hold simulator with injectable clock and serialized mutation. Test overlapping groups, expiry, idempotency, and a fake payment that times out then resolves. Then move the state into a real transactional database and run concurrent tests; do not confuse the single-process simulator with distributed correctness. No obligation to finish today.
