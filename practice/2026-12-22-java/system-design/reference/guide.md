# Parking lot — worked guide (read after your attempt)

This is one defensible design, not the answer to memorize. All workload numbers and service objectives below are illustrative assumptions to negotiate with the interviewer, not measured facts.

## 1. Clarify the product and correctness contract
Ask whether the lot assigns individual spaces or simply admits drivers by available capacity; whether each space has a sensor; whether gates can operate offline; how accessible/EV/oversize parking is authorized; whether payment, reservations, and dynamic pricing matter; and whether one driver may leave and reenter. Ask what happens if a driver ignores an assignment. Physical safety and emergency exit take priority over revenue or software bookkeeping.

Baseline: one facility, 1,000 spaces across five floors; assigned spaces, ticketed entry, staff overrides, optional occupancy sensors, fixed hourly payment. No advance bookings initially. A ticket identifies one parking session. Staff can close a space or floor, but a closure must not silently evict an occupant. Driver can use only eligible space types; accessible eligibility is a policy input, not inferred from a plate. Design for fast entry and exit, not perfect display accuracy. Assume p95 allocation latency <300 ms inside the facility network, signs may lag by 5 seconds, no two confirmed assignments of the same space.

Separate safety/correctness from availability: a sign can be stale, a committed assignment cannot double-book. A physical observation is evidence, not automatically a legal assignment. Model unknown sensor state and reconciliation.

## 2. Estimate before choosing components
Assume 3,000 visits/day per facility, 2 entry/exit requests per visit, plus payment and sensor updates. Six thousand gate operations/day / 86,400 = 0.069/s average; if 300 enter and 300 exit in a 15-minute event peak, 600/900 = 0.67/s; provision for a 10x short burst (~7/s). Actual gate mechanical throughput is likely the tighter constraint, measure it. A 1,000-space sensor fleet with one heartbeat per 30 s gives ~33 messages/s; at 200 bytes each ~6.7 KB/s payload, ~576 MB/day if all heartbeats retained (33.3*200*86,400). Keep latest observations and compact or expire heartbeats instead of storing them forever. Visits at 500 bytes per record cost 3,000*500*365=547.5 MB/year before indexes and replication. A central deployment with 100 comparable facilities has ~300,000 visits/day and ~3,333 heartbeats/s; partition by facility and avoid a global write lock.

Little's law: if peak arrivals are 20/min and average dwell time is 40 min, expected concurrent demand is 800 under a stable regime, not a guaranteed upper bound. Compare with 1,000 spaces and eligibility mix. Admission queues grow if arrival rate exceeds gate service rate; 4 gates with 12 s per car serve 20/min total under ideal conditions. More application servers will not fix that physical bottleneck.

## 3. Model authoritative data and access patterns
Facility(id, name, zone); Floor(id, facility_id); Space(id, facility_id, floor_id, kind, distance_rank, state, version); Session(id, facility_id, space_id, vehicle_token, state, entry_at, exit_at, price_version); AllocationRequest(facility_id, request_id, payload_hash, session_id, outcome); Payment(session_id, provider_ref, amount_minor, status); Observation(space_id, device_id, sequence, occupied, observed_at, received_at); Outbox(event_id, facility_id, payload, published_at). One facility has many floors/spaces; one space has many historical sessions but at most one active assignment. Keep personal data minimal, access-controlled, and time-limited.

Possible states: space AVAILABLE, HELD, OCCUPIED, OUT_OF_SERVICE, UNKNOWN. Track sensor state separately from logical state; a conflicting observation blocks allocation pending reconciliation. Session state ENTERING, PARKED, EXITING, CLOSED, CANCELLED; define valid transitions. Payment has separate state so money is not conflated with physical exit. Use UTC instants and currency minor units; snapshot tariff version at entry. Treat ticket/session IDs as unguessable external credentials if exposed.

Primary accesses: eligible free space by facility/kind and proximity; active session by ticket; active space assignment; availability by floor/kind; unpaid sessions; device's latest observation; daily revenue and occupancy history. Writes are entry, confirmed park, exit, closures and sensor events. Avoid scanning historical sessions for a gate allocation.

Example PostgreSQL-like constraints (adapt to engine):
```sql
CREATE UNIQUE INDEX one_active_per_space
ON sessions(space_id)
WHERE state IN ('ENTERING','PARKED','EXITING');
CREATE UNIQUE INDEX unique_request
ON allocation_requests(facility_id, request_id);
CREATE INDEX free_by_type_rank
ON spaces(facility_id, kind, distance_rank, id)
WHERE state='AVAILABLE';
CREATE INDEX sessions_by_facility_time
ON sessions(facility_id, entry_at);
```
Foreign keys or composite facility/space constraints prevent cross-facility mistakes. Add CHECK constraints for states and nonnegative fees. Use a transaction and consistent lock order for all state changes. Indexes accelerate access but incur write/storage cost. If distance depends on gate, use a rank table or calculate for candidates; a single global rank is only a baseline.

## 4. Simplest baseline and interfaces
Gate terminals -> local facility service -> durable transactional store. Staff console uses same service. Sensor ingestion updates observations and schedules reconciliation. Signs consume derived counts or periodically poll. Payment integration uses provider calls outside allocation transactions. An outbox makes committed state changes available to signs/analytics; delivery is at-least-once, consumers deduplicate by event ID or version. Start as a modular service, not a fleet of microservices. One facility-local authority can keep working through WAN failure.

POST /entries {request_id, gate_id, vehicle_kind, eligibility} -> session_id, space_id, assignment_version OR full/retry. GET /availability?facility=... -> counts, as_of. POST /sessions/{id}/park-confirmation {event_id, observation}. POST /sessions/{id}/exit-request {request_id}. POST /sessions/{id}/exit-confirmation {event_id}. POST /spaces/{id}/closure {request_id, reason}. Authenticate gates/staff, scope by facility, authorize changes. Reusing a request ID with a different payload returns conflict rather than another allocation.

Entry transaction: claim the request key via unique insert; on conflict return committed stored response after validating payload hash. Select suitable available row with lock; recheck eligibility and sensor status; transition to HELD, create ENTERING session and write outbox + stored response in same transaction. Commit before printing assignment or opening gate. A representative candidate query:
```sql
SELECT id FROM spaces
WHERE facility_id=:f AND kind=:kind AND state='AVAILABLE'
ORDER BY distance_rank,id
LIMIT 1 FOR UPDATE SKIP LOCKED;
```
SKIP LOCKED improves concurrency but a temporarily locked candidate does not imply truly full; retry boundedly or return busy, not a definitive full response. Define fallback eligibility and preserve scarce specialized spaces for eligible users. A conditional update (state/version matches) with row count check is another defensible approach. Unique active assignment is defense in depth. Never hold a transaction open while waiting on a barrier or provider.

After commit, gate receives a durable command ID and acknowledges barrier execution; retries must not open twice blindly. Driver parks, confirmation updates session and space. A HELD timeout is not proof of a free space: if entry gate opened or sensor is uncertain, mark UNKNOWN or reconcile before reuse. Staff override audited, with reason.

Exit: compute fee from session/tariff and trusted time, create idempotent payment intent. Handle duplicate/out-of-order callbacks with unique provider references and monotonic transitions. On timeout check provider state before charging again. Authorize exit after success or explicit exception policy; confirm physical exit before releasing assignment. For safety, emergency exit is allowed and billing reconciled later. Close session and release space atomically if current session/version still matches, no closure pending, and observation permits reuse. Do not release a new assignment due to a delayed old exit event.

## 5. Algorithms and alternatives
For a single facility of 1,000 spaces, a linear scan under a short lock is easy to reason about and may meet latency targets. Indexed ordered lookup avoids scanning when scale/traffic grows; B-tree lookup roughly logarithmic plus candidates. For nearest compatible space in memory, maintain a heap or ordered set per kind/floor. Heap insert/extract O(log S), peek O(1); arbitrary removal is tricky without a handle or lazy invalidation. Use versions, rebuild after excessive stale entries; heap is a derived optimization, not authority. An ordered set supports removal in O(log S). Multiple gates may need distinct rankings; shared per-floor sets then choose across eligible floors. Another approach is capacity-only admission with counters and signs, simpler and better for free-choice lots but cannot promise a specific space. Atomic capacity decrement still needs safeguards for sensor discrepancies and type eligibility.

Compare: database transaction baseline: durable, simple concurrency, potential contention and WAN dependence. Facility-local single writer/actor: serialized operations and clear ordering, fast for small facility, but persist before response, use recovery replay and avoid two leaders. Partition by facility: isolates failures and scales, but cross-facility reservation becomes a coordinated workflow. A distributed lock alone is insufficient without fencing tokens or authoritative write conditions; lock expiry can allow two owners. Do not add caches until measuring bottlenecks. Eventual counts are useful for signs, never use stale cache as sole authority for admission.

## 6. Progressive constraints (practice adapting in order)
A. Four gates simultaneously ask for last compatible space. Show transaction interleaving: A locks row, B skips/retries; A commits session; B rereads no candidate. If A rolls back, B may succeed. Unique constraint prevents two active sessions even if service logic regresses. Measure contention and busy response.

B. Sensors are noisy and events arrive out of order. Use per-device monotonic sequence scoped to boot epoch, authenticate device, dedupe, reject stale versions, timestamp receipt. A reboot resets sequence, so epoch/registration matters. A sensor occupied with no session triggers staff reconciliation, not a fabricated session. Distinguish availability count from occupancy estimate; confidence/age visible.

C. Internet outage for two hours. If each facility has a durable local authority, continue local allocation, buffer analytics/outbox and sync when WAN returns. Payment may need offline rules or pay-later policy; never promise provider approval. If authority itself fails, fail closed for normal admission or use a strictly fenced manual allocation pool; allow safe emergency egress. Avoid split brain; do not allocate from two disconnected copies of same inventory. Recovery replays durable commands and reconciles physical state. State recovery point/time targets explicitly.

D. Add 100 facilities and app availability. Route writes by facility ID, keep each facility authoritative. Central read model aggregates availability with freshness timestamps; bounded staleness is acceptable for discovery. No cross-facility atomic inventory operation needed unless reservations demand it. Sensor traffic may dwarf gate traffic; batch heartbeats, alert on age, rate-limit reconnect bursts. Partition event streams by facility or device if preserving sequence. Avoid globally ordering unrelated events.

E. Introduce reservations for future times. Current availability no longer suffices. Ask whether specific space or type capacity is promised, whether grace periods and no-shows exist, and how to handle overstays. For specific space, model half-open [start,end) intervals with nonoverlap constraint (e.g., PostgreSQL exclusion constraint) or serialize per space and check start < existing_end AND end > existing_start. For type capacity, use interval sweep or time buckets with conservative boundary rounding and transactional inventory updates. Never assume departure before it occurs. Holds expire with version checks; payment and booking workflow use idempotency and compensating cancellation. Discuss oversell policy and alternative facility. Time zones/DST: store UTC instants, show local time, clarify ambiguous local input.

F. Optimize routing from a specific gate to a suitable spot. Model aisles as graph with one-way edges, closures, walking vs driving costs, and space nodes. Precompute per-gate rankings or use BFS for unit edges, Dijkstra for nonnegative costs. Recompute on topology changes. A shortest route does not guarantee availability: choose and validate the assignment atomically. Compare precomputation memory O(g*S) with dynamic search latency.

## 7. Failure matrix and test plan
- Duplicate entry after response lost: same request key returns same committed outcome; simulate commit followed by dropped response.
- Two entry attempts for one space: at most one committed active session; barrier never opens for loser; race test with two clients.
- Device reports old vacant after next occupant arrives: version/epoch and physical reconciliation prevent release; test reordered events.
- Payment succeeded but callback lost: query provider by idempotency key; no second charge; simulate timeout.
- Exit callback arrives twice or late: close idempotently using session/version; no new assignment released.
- Service restart after allocation before gate ack: durable command state, query device and reconcile; not a second allocation.
- Database down or partition: safe admission policy and emergency exit; restore with backups, replay, reconcile. Run outage drill.
- Sign incorrect: display as-of time and degrade gracefully; alert on drift, rebuild counts from authority. Do not deny/allow entry solely from sign.
- Clock skew/overstay: use authoritative server instants; compare sensor receipt and observed times; staff resolution. Test DST and boundary tariffs.

Metrics: p95/p99 entry latency, busy/full rates, allocation conflicts, physical/logical drift, gate command age, duplicate payment alerts, stale sign age, outbox lag, free count by kind, sensor freshness and reconciliation backlog. Load test at burst targets and with reconnect spikes; correctness assertions under concurrency are more important than an average latency graph.

## 8. Interviewer follow-ups (one at a time)
1. Two gates race for the last EV space. Draw the exact interleaving and recovery if winner crashes.
2. A car ignores its assignment and parks in another spot. How do you preserve both safety and availability?
3. The payment provider charged the card but your request timed out. What can you safely retry?
4. One facility loses WAN access. Which operations are possible and what information becomes stale?
5. The operator wants 100 facilities and advance reservations. Which parts of the baseline change, and why?
6. How would you measure whether a heap is worth introducing? What is the actual bottleneck?
7. If asked to support reservations and routing together, which correctness properties cannot be weakened?

Optional weekly implementation candidate: in-memory allocator with thread-safe idempotent request keys, eligibility sets, release-by-session and a concurrent test that proves only one of N callers can reserve the final spot. Then discuss what persistence would change. Not additional mandatory homework.

## 9. Rubric (40 points, only after an actual attempt)
For each dimension: 0 absent, 1 major gaps, 2 partial with important unaddressed issue, 3 coherent baseline with explicit assumptions, 4 justified with edge cases and quantified reasoning where relevant, 5 strong evidence plus successful adaptation. Score observed work, not agreement with this guide.
| Dimension | Evidence for 3 | Evidence for 5 |
|---|---|---|
| Requirements | Clear scope and actors | Clarifies physical observability, safety, consistency vs freshness |
| Data model | Space/session relationships and access patterns | Active uniqueness, state transitions, idempotency, retention and indexes |
| Architecture | End-to-end entry/exit baseline | Explains durable authority and payment/device failure boundaries |
| Algorithmic efficiency | Identifies candidate selection cost | Compares scan/index/heap with real workload and invalidation |
| Scale | Estimates workload with units | Distinguishes physical bottleneck, sensor rates, facility partitioning |
| Correctness/reliability | Prevents double assignment | Concrete interleavings, retries, recovery and physical reconciliation |
| Tradeoffs | Two defensible options | Explains what changes decision and operational costs |
| Adaptability/communication | Revises when challenged | Preserves invariants while responding to unfamiliar constraints |

Goal >=32/40 with no dimension below 3 across three unseen mocks. Do not assign today's score until the learner provides evidence. Record one targeted improvement, not a pile of make-up work.
