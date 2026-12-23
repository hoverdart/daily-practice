# Calendar scheduling — worked guide (read only after an attempt)

This is one defensible design, not an answer to memorize. Treat the assumptions below as hypothetical interview inputs, not measured facts.

## 1. Clarify the product
Ask who owns an event, who can see details, whether invitations can be declined, whether overlaps are allowed, and whether meeting rooms are exclusive resources. Can users schedule across organizations or offline? What is recurring? What counts as a successful write?

Baseline: an organization with user calendars, one-off events, invitations/RSVPs, free/busy search and optional exclusive rooms. Personal events may overlap; room bookings must not. Invitees can reject. Meeting organizers edit/cancel, attendees RSVP, users can view authorized calendars. Only busy intervals are exposed to ordinary coworkers. No external calendar sync or recurrence initially. Target p95 <300 ms for a typical one-week view and a small scheduling search; confirm writes only after durable commit. Aim 99.9% monthly service availability (roughly 43 minutes of downtime in a 30-day month), with correctness prioritized for room allocation.

## 2. Quantitative model
Assume 100,000 active users, 10 week/day views and 2 event mutations per active user daily. This is 1,000,000 views/day / 86,400 ≈11.6 average requests/s, and 200,000 mutations/day ≈2.3/s. At 10x peak: 116 reads/s, 23 writes/s. If each mutation involves 5 attendees on average, fanout is about 1 million attendee updates/day ≈11.6/s average, 116/s peak. These are independent workloads, not all client calls.

For storage, assume 0.5 new events/user/day (the other mutations edit, RSVP or cancel), 50,000 new events/day. At 1 KB/event + five 200-byte membership rows = 2 KB/event, about 100 MB/day or 36.5 GB/year raw, excluding indexes, replicas and logs. If a typical view sends 20 entries x 300 bytes = 6 KB, 1 million views/day ≈6 GB/day payload, 116 peak reads/s ≈696 KB/s. Free/busy queries involving 20 calendars over 30 days may dominate storage reads despite low QPS. Measure rows scanned, latency by calendar count and time range, and hot-room conflict rate. These estimates justify starting simply; they do not prove a database capacity.

## 3. Data model and access patterns
Use canonical event IDs and membership records; do not copy editable event details to each attendee as independent truth. Example relational schema (types illustrative):
```sql
CREATE TABLE calendars (
  id bigint PRIMARY KEY, owner_id bigint NOT NULL, tz text NOT NULL
);
CREATE TABLE events (
  id bigint PRIMARY KEY, organizer_id bigint NOT NULL,
  title text NOT NULL, starts_at timestamptz NOT NULL,
  ends_at timestamptz NOT NULL, version bigint NOT NULL,
  cancelled boolean NOT NULL DEFAULT false,
  CHECK (starts_at < ends_at)
);
CREATE TABLE event_members (
  calendar_id bigint REFERENCES calendars(id),
  event_id bigint REFERENCES events(id),
  rsvp text NOT NULL,
  PRIMARY KEY(calendar_id,event_id)
);
CREATE TABLE room_bookings (
  event_id bigint REFERENCES events(id),
  room_id bigint NOT NULL,
  starts_at timestamptz NOT NULL,
  ends_at timestamptz NOT NULL,
  CHECK(starts_at < ends_at),
  PRIMARY KEY(room_id,event_id)
);
CREATE INDEX members_event ON event_members(event_id);
CREATE INDEX event_start ON events(starts_at);
CREATE INDEX room_start ON room_bookings(room_id,starts_at);
```
Also calendar ACL (calendar_id, viewer_id, permission), idempotency keys (actor_id, request_id, request_hash, result), and an outbox (id, event_id, version, payload, delivery status). Enforce organization/tenant boundaries with authorization on every access. Event organizers must be authorized to modify an event, attendees only their own RSVP, and details are filtered before returning. If times are duplicated in room_bookings, keep them transactionally consistent on updates.

View for calendar c and half-open window [a,b):
```sql
SELECT e.id,e.title,e.starts_at,e.ends_at,e.version,m.rsvp
FROM event_members m JOIN events e ON e.id=m.event_id
WHERE m.calendar_id=:c AND NOT e.cancelled
  AND e.starts_at < :b AND e.ends_at > :a
ORDER BY e.starts_at,e.id;
```
The member primary key filters by calendar, but the planner may still join all historical memberships; a global start index is not a guarantee of a fast two-sided overlap query. For long histories, use a derived per-calendar occurrence index with (calendar_id,starts_at) plus end filtering; a range-aware index can improve long-overlap searches. Benchmark and EXPLAIN representative short/long events. An index on start alone must not use starts_at >= a: that misses meetings already in progress. Paginate with stable cursor (start,id) where needed and specify how updates between pages are handled.

## 4. Baseline architecture
Client -> authenticated application API -> transactional relational DB. Keep one service initially; a background worker consumes committed outbox records for email/push. Calendar query and availability can read from the primary at first. Clients display local times derived from instants and time zones.

Interfaces:
- POST /events (idempotency key, attendees, local time with zone, duration, optional room); returns canonical event and version or conflict.
- GET /calendars/{id}/events?from=&to=, authorization and bounded time range.
- PATCH /events/{id} with expected version; 409 on stale edit; cancel via versioned update.
- PUT /events/{id}/rsvp (idempotent per member, reject if event no longer active).
- POST /availability with participant IDs, time range, duration; returns suggested slots, not guarantees.

Create in one transaction: authenticate/authorize; resolve time; validate duration and attendees; if a room is needed serialize allocations for that room; create event/member/bookings, record idempotency outcome and outbox message; commit; reply. No notification is sent before commit. An organizer change checks expected version, adjusts room bookings and member state, increments version, emits outbox. Retry workers at least once; use notification dedup keys (event, version, recipient, type); downstream delivery may still duplicate if the provider lacks idempotency. Deliveries never control booking truth.

## 5. Availability algorithm and correctness
Fetch authorized busy intervals overlapping a bounded search horizon, clip them to that horizon, sort by start, merge, then inspect gaps >= requested duration. For k busy intervals, O(k log k) time, O(k) memory; if each calendar supplies ordered runs, k-way merge is O(k log p), p participants, plus output. Intersect working hours and apply declared rules for tentative/declined/all-day events; do not silently treat every event as busy. Half-open intervals make a meeting ending at 10:00 compatible with one starting at 10:00. Example: horizon 9–12; busy 9–9:30 and 10–11 from one attendee, 9:15–10:15 from another. Union 9–11, gap 11–12. A 30-minute meeting can start at 11–11:30. This algorithm returns candidates only; other users may write immediately afterward.

Race: A and B both see room free and create overlapping bookings. A read then write without coordination violates exclusivity. One solution: lock a stable room row with SELECT ... FOR UPDATE in a transaction, check the overlap predicate on current committed data (READ COMMITTED with query after lock acquisition), and insert before releasing lock. All writers (including edits and cancellations) must use the same protocol. If moving a booking across rooms, acquire room locks in sorted ID order to avoid deadlock, then validate old version and new availability. Or use a DB exclusion constraint (e.g., PostgreSQL GiST with btree_gist for room equality and tstzrange(...,'[)') overlap) as an authoritative invariant and handle conflicts. A unique constraint on (room_id,start) is insufficient for arbitrary overlap. A discrete slot table with unique room/slot keys works if the product restricts starts/durations to fixed slots; it adds write amplification and rounding semantics.

Lost updates: two organizer tabs edit version 7; atomically update WHERE id=? AND version=7, increment to 8. The loser refetches and decides whether to retry. Ensure member/room changes occur only with the successful update. Request retry after network timeout: unique actor/request key, compare payload hash, return prior committed result. Invitation/cancellation race: verify current event state inside transaction; outbox version guards or per-event order prevent stale jobs overriding newer state. Notifications may be delayed but canonical reads remain correct.

## 6. Progressive interviewer changes
Introduce one at a time; ask the candidate to update the design before revealing suggestions.

A. "Support recurring meetings every Tuesday at 9 AM, including DST and one-off exceptions." Store local wall time, IANA zone, recurrence rule, series ID and exceptions keyed by original occurrence identity. Do not generate an infinite series. Expand bounded windows; cache/materialize next N days for frequent queries, regenerate on changes. Use explicit policies for nonexistent/ambiguous times; a local 9 AM recurrence does not equal adding exactly 168 hours in UTC at DST boundaries. Store event instant and original zone; for all-day events use local date range semantics. Decide edit occurrence vs series vs this-and-future (split series). For exclusive recurring rooms, either guarantee only booked finite horizon and explicitly disclose limits, or require finite end and atomically allocate all occurrences within allowed bounds. Never promise infinite exclusive reservations.

B. "A manager searches across 500 calendars; ordinary users must not see private event titles." Bound range and concurrency. Bulk fetch only busy times after access checks. For read-heavy common horizons, per-calendar merged busy blocks or coarse bitmaps can speed queries, with exact verification of edge slots. Bitmaps trade precision for speed. Use a versioned per-calendar derived view; asynchronous refresh means suggestions can be stale. Do not expose calendar existence, event IDs, titles or owner-only attributes through free/busy errors; apply org policy and rate limits.

C. "Scale to 10 million active users and multiple regions." At 100x baseline, ~11,600 peak view requests/s and ~2,300 peak mutations/s. Revisit measurements first. Add read replicas for tolerant views, cache versioned busy summaries, shard by organization/calendar with attention to cross-calendar event membership. A single canonical organizer shard plus asynchronous fanout can temporarily show inconsistent views; define a read-your-writes path and reconcile versions. Keep each exclusive room under one authoritative write owner; do not accept conflicting allocations independently during partitions. Multi-region failover must fence the old writer; availability may be sacrificed for room correctness. Separate notification workers only when throughput/operational isolation justify it.

D. "External calendar changes arrive duplicated and out of order; clients can edit offline." Provider mapping (provider,external_id,account), version/cursor, durable sync checkpoint, idempotent upsert; reconcile periodic full snapshots after expired cursor. Use optimistic versioning and explicit conflict policy, not blind timestamp last-write-wins for room allocation. Offline events remain provisional until accepted. Protect OAuth credentials and minimize permissions.

## 7. Alternative designs and decision
- Normalized SQL baseline: simplest atomic multi-entity updates and constraints, but range/attendee joins become expensive as histories grow.
- Denormalized per-calendar read model: fast range queries and independent partitions; versioned replication, duplicated data, and more difficult read-your-writes. Keep canonical truth separate.
- In-memory sorted sets / interval trees for busy search: good for bounded working set and repeated queries; must rebuild and invalidate, and cannot replace durable booking invariants. Interval tree can prune overlap queries, sweep/merge is easier for bulk search.
- Fixed-slot bitmap: fast intersections via bit operations; loses arbitrary-minute precision unless refined. Exact validation remains necessary.

Choose based on workload and guarantee. At baseline, normalized transactional storage and bounded queries are sufficient starting points, subject to benchmarks. Add indexes/derived views when measured latency calls for them.

## 8. Operational and testing checklist
Metrics: p50/p95/p99 latency by time range and participant count, DB query rows examined, transaction lock wait/conflicts, retry/dedup rate, outbox oldest age and notification failures, stale read-model lag, authorization denies, room invariant violations. Alert on breach of correctness regardless of QPS. Backups plus point-in-time recovery; test restore and define RPO/RTO (e.g., target RPO 5 min, RTO 1 h, then validate against durability requirements). Audit event modifications and ACL changes without logging sensitive descriptions. Test concurrent overlapping writes, adjacent intervals, events spanning range start, identical request keys, stale versions, cancel/edit collisions, retries before/after commit, DST spring/fall, recurrence exceptions, ACL revocation and stale replicas. Use deterministic clock tests and concurrency barriers. Consider deletion/retention and tenant isolation.

## 9. Interview follow-ups (one at a time)
1. Which constraints are strict versus merely user preferences?
2. Why can a user see a suggested time yet fail to book it?
3. Two requests race for an overlapping room. Walk through exact interleaving and your transaction.
4. What breaks if you query by starts_at >= window_start?
5. A 9 AM recurring meeting crosses DST. What is persisted and why?
6. How do you recover when notification delivery fails after committing a meeting?
7. What changes when availability queries grow from 5 to 500 attendees?
8. What happens during a region partition or organizer edit from two devices?

## 10. Evaluation rubric
Score each 0–5 based on actual evidence only. General scale: 0 absent, 1 major misconceptions, 2 partial with substantial prompting, 3 sound baseline, 4 clear and defended under a change, 5 robust reasoning including boundaries and alternatives. Don't assign a grade before attempting.

| Category | 3/5 baseline | 5/5 evidence |
|---|---|---|
| Requirements | Explicit actors, scope, guarantees | Negotiates privacy, overlaps, recurrence, failure and priorities |
| Data model | Events, calendars, members, query access | Keys, versions, permissions, intervals, indexes and lifecycle |
| Architecture | Coherent end-to-end flows | Separates durable truth from derived views; evolves with measurements |
| Algorithmic efficiency | Correct overlap and free/busy | Complexity and edge cases; alternatives under large fanout |
| Scale | Reasonable estimates with units | Peak, fanout, storage, latency bottlenecks; scales selectively |
| Correctness/reliability | Handles concurrent booking and retries | Atomic invariants, failure interleavings, fencing, idempotency |
| Tradeoffs | At least two defensible options | Connects cost, semantics and operational complexity |
| Adaptability/communication | Clear explanation, responds to one change | Revises assumptions/design coherently under multiple changes |

Target 32/40 and no category below 3 across three unseen mocks. Record actual mistakes, not inferred mastery.

Optional subsystem this week: implement an in-memory interval free/busy function and tests for half-open edges, ongoing events, multiple calendars and variable duration. Then describe what would need to change to guarantee exclusive booking across concurrent processes. No need to implement if today's time budget is exhausted.
