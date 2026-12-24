# Course registration — worked interview guide

**Stop if you have not attempted the prompt.** This is one defensible design, not an answer to memorize. All numbers below are illustrative assumptions for a fictional university, not claims about UC Berkeley's actual system.

## 1. Scope and requirements (0–10 minutes)
Ask who registers, when, which unit consumes capacity (lecture, section, or linked bundle), whether prerequisites are enforced, whether conflicts are prohibited, and what waitlist priority means. Can staff override eligibility or reduce capacity? Does enrollment guarantee a seat immediately? What happens to students already enrolled when policy changes? Is this single-campus or multi-tenant?
Baseline: students browse term offerings, enroll/drop one section, view schedule, join a FIFO waitlist, and staff manage capacities. Authentication and term-specific appointment windows are required. Use snapshot eligibility and prohibit overlapping meeting times; permit explicit audited staff overrides of eligibility, not of the capacity invariant. Assume one section per course per student; linked labs, payment, academic records management and cross-campus registration are later extensions.
Correctness: never oversell, never duplicate active enrollment, enforce eligibility and conflicts, preserve durable outcomes on retries, honor the defined waitlist policy. Catalog browsing can be slightly stale; enrollment decisions cannot. Example objectives: p95 browse <300 ms, p95 enroll <1 s when admitted to service, 99.9% availability during registration; a queued request is explicitly not a confirmed seat. Measure actual latency, success and fairness rather than assuming these targets are met.

## 2. Workload and sizing (10–15 minutes)
Assume 40,000 students, 8,000 sections per term, average five enrolled sections/student => 200,000 enrollments/term. Assume 20,000 students arrive over 10 minutes, each issues 20 browse and 5 mutation requests. Average burst = 400,000/600 ~667 reads/s and 100,000/600 ~167 writes/s. A 5x instantaneous safety factor gives ~3,335 reads/s and ~835 writes/s; not a forecast, a load-test target. A single hot section may receive 1,000 attempts in 10 seconds = 100 attempts/s even if overall throughput looks modest.
If catalog read responses average 10 KB, peak outbound data ~33 MB/s (3,335*10 KB); 1 KB write payloads give ~0.84 MB/s ingress. At ~300 bytes per active enrollment, 200,000*300 = 60 MB/term raw; 10 terms ~600 MB before indexes, row overhead, history and replicas. Suppose 1 million audit/request events/term at 500 bytes => 500 MB/term, 5 GB for ten terms. The real footprint must be measured. Small storage does not imply easy concurrency. Estimate lock hold times: if a hot section's transaction holds its lock 10 ms, one serial lock lane can sustain at most ~100 operations/s ignoring overhead. A spike of 100/s already saturates that lane; queues and admission control matter.

## 3. Entities, queries and invariants (15–25 minutes)
A relational model is convenient for constraints and multi-row transactions. Example PostgreSQL-style SQL (abbreviated, illustrative):
```sql
CREATE TABLE student (id bigint PRIMARY KEY);
CREATE TABLE course (id bigint PRIMARY KEY, title text NOT NULL);
CREATE TABLE section (
 id bigint PRIMARY KEY, term text NOT NULL,
 course_id bigint NOT NULL REFERENCES course(id),
 capacity int NOT NULL CHECK(capacity >= 0),
 taken int NOT NULL DEFAULT 0 CHECK(taken >= 0 AND taken <= capacity)
);
CREATE TABLE enrollment (
 student_id bigint REFERENCES student(id), section_id bigint REFERENCES section(id),
 term text NOT NULL, course_id bigint NOT NULL REFERENCES course(id),
 PRIMARY KEY(student_id, section_id), UNIQUE(student_id, term, course_id)
);
CREATE INDEX enrollment_section ON enrollment(section_id);
CREATE INDEX section_term_course ON section(term, course_id);
CREATE TABLE meeting (
 section_id bigint REFERENCES section(id), weekday int,
 start_min int, end_min int CHECK(end_min > start_min),
 PRIMARY KEY(section_id, weekday, start_min)
);
CREATE TABLE waitlist (
 section_id bigint REFERENCES section(id), student_id bigint REFERENCES student(id),
 position bigint NOT NULL, PRIMARY KEY(section_id, student_id),
 UNIQUE(section_id, position)
);
CREATE TABLE request_log (
 student_id bigint REFERENCES student(id), request_key text,
 payload_hash text NOT NULL, outcome jsonb NOT NULL,
 PRIMARY KEY(student_id, request_key)
);
```
In production enforce consistency of enrollment.term/course_id with section via composite FK or derive them under a transaction. Keep enrollment as active rows; store immutable audit events for drops separately. A section counter is denormalized; enforce that all modifications go through the same transaction and periodically reconcile count(*) to taken. Define waitlist positions under section lock (per-section monotonic counter, not unsynchronized MAX). Additional tables: prerequisite edges, completed-course snapshot, term appointment, versioned eligibility rules, transactional outbox. Meeting time assumptions: half-open intervals in a single term time zone; multi-campus and irregular dates need calendar-aware occurrence representation.
Access patterns: catalog by term/course/department/filter (indexed and paginated); student schedule by student/term; section roster by section_id; waitlist head by section/position (unique index); eligibility from indexed completed-course rows. Example overlap predicate: same weekday AND existing.start_min < new.end_min AND new.start_min < existing.end_min. Adjacent classes do not conflict. For a small student's schedule, scanning meetings is reasonable. For catalog search start with ordinary indexed filtering; add full-text index if measured need.
Eligibility is not necessarily reachability: define AND/OR prerequisites, co-requisites and minimum grades; a graph alone cannot encode all policies. Precompute or validate versioned prerequisite rules with cycle detection when publishing them, not on every enrollment. Clarify whether transitive prerequisites are redundant after checking completed courses.

## 4. Baseline architecture (25–40 minutes)
Client -> authenticated API -> registration service -> primary transactional database. Catalog read service may use a cached/indexed projection and read replicas; registrations and authoritative schedule confirmations use primary. A background worker sends notifications from a committed outbox. Initially deploy one modular service and a database with backups and standby rather than many microservices.
API examples:
- GET /terms/{term}/sections?course=...&cursor=... returns catalog and approximate availability.
- POST /enrollments {section_id, request_key} returns confirmed, full, ineligible, conflict, or already enrolled; same key and payload returns the same committed outcome. Reject reused key with different payload.
- DELETE /enrollments/{section_id} with a request key returns durable drop status.
- POST /waitlist/{section_id}, GET /me/schedule, staff-only capacity update and audit.
Use authenticated actor, no trusting student_id from the browser; enforce student/staff authorization and minimize exposure of grades and rosters.

### Enrollment transaction
1. Begin transaction; lock student's row (SELECT ... FOR UPDATE). This serializes that student's operations, including retries and schedule checks. Look up request_log; if existing, return matching prior result, else reject mismatched payload.
2. Lock section row. Check registration window and immutable/versioned eligibility snapshot and compare meeting times with active schedule. All operations changing those facts must coordinate with this protocol or invalidate/recheck appropriately.
3. Enforce waitlist policy: if queue exists, do not let new arrivals jump it; return full/waitlist option. Otherwise check taken < capacity and no duplicate course.
4. Insert enrollment and increment taken in the same transaction. Write outcome (also for a definitive business rejection), audit and outbox event if needed. Commit; return confirmed only after commit.
Alternative capacity guard: UPDATE section SET taken=taken+1 WHERE id=? AND taken<capacity RETURNING id; zero rows means no seat. Enrollment insert and counter update must both commit or both roll back. Unique violations cannot be ignored after incrementing; handle using rollback/retry or a savepoint. Student lock makes concurrent enrollments in conflicting sections serialize. Database constraints remain defense in depth. Avoid remote calls under a lock. A crashed transaction rolls back; after lost response retry same request_key.
For multiple locks, always acquire student then sections in sorted order. Staff changes acquire section lock and must not take student locks in the opposite order; changing meeting times or eligibility after enrollment requires an explicit version/migration policy. Keep external side effects after commit.

### Drop and waitlist
Drop is an idempotent transaction using student then section lock, deletes active enrollment if present and decrements once. If a queue exists, newly freed seats remain reserved for eligible queued students; enqueue an outbox promotion signal. Promotion worker reads queue head, then locks that student followed by section, revalidates head, eligibility, schedule, and available capacity. If head changed, restart; if ineligible, remove with audit and advance; define whether that is permanent or temporary in policy. Insert enrollment, decrement queue membership, increment taken and write event atomically. Multiple workers race safely under locks and recheck. Sweep sections with available seats and queued students periodically to recover lost scheduling signals. Avoid holding section lock while acquiring student lock. Choose FIFO by committed queue position, not wall clocks. If a waitlisted student needs consent, introduce a durable offer/expiration state and count reserved seats as well as active seats; release only once.

## 5. Failure and race scenarios
- Two students, one remaining seat: both compete for same section lock. Only the first eligible transaction can increment; the second sees no capacity.
- One student, two conflicting sections: locking section only fails because both transactions could check old schedules. The student lock serializes both.
- Duplicate retry after commit but before response: request log returns original result, no second seat. Duplicate payload with different key is blocked by uniqueness; define already-enrolled result.
- Worker crash after commit before notification: outbox relay retries; notification consumer deduplicates by event ID; do not promise exactly-once delivery.
- Staff reduces capacity below current enrollment: reject or use explicit audited policy; never silently evict. Avoid stale reads deciding availability.
- Failover: acknowledge only durably committed transactions; asynchronous replica failover can lose acknowledged writes, so define recovery-point objective and use appropriate synchronous replication/fencing if zero loss is required. During uncertain authority, fail closed for enrollment; browsing may remain available.
- Eligibility changes during writes: use term-fixed snapshots or coordinate policy versioning and locks. Explicitly define whether existing enrollments are grandfathered. 
Tests: barrier-start 100 concurrent contenders for 1 seat; assert count=1; duplicate requests from parallel clients; conflicting schedule requests; replay a lost response; crash after commit; drop/promotion races; test stale cache; reconcile counts. Metrics: lock wait, transaction latency, per-section contention, duplicate keys, waitlist lag, invariants violated, errors, queue depth, retry rate.

## 6. Progressive constraints and alternatives (40–55 minutes)
A. 100x catalog traffic but ordinary writes. Serve catalog from caches/CDN with term/version keys, read replicas for browse, pagination and short TTL for approximate capacity. Keep authoritative writes primary. Invalidate on staff edits; user schedule read-your-writes stays primary. No need for write sharding yet.
B. 10,000 users fight for 30 seats. Admission-control queue, per-student rate limit, randomized backoff, per-section bounded work queues, transparent wait status. A single section remains fundamentally contended; adding service instances does not remove serial capacity decisions. Option: per-section durable actor processes ordered requests, persists each decision before acknowledgement; needs failover/fencing and idempotency and coordination with student conflicts. Another option: periodic batch lottery rather than FIFO; a policy decision improving fairness under simultaneous arrival, but increases latency and changes guarantees. Do not conflate UI ordering with authoritative ordering.
C. Linked lecture/lab bundles and swaps. Lock student then all section IDs in sorted order, validate capacities and schedule excluding dropped rows, apply all changes atomically. A failed swap preserves existing seat. Never confirm a partial bundle. If data is sharded across databases, discuss distributed transactions or explicit reservation/saga with expiry and compensation; saga alone does not give immediate atomic visibility. Prefer co-location or single DB if scale allows.
D. Multiple campuses and policy groups. Partition by campus/term where invariants stay local, isolate hot terms, route registration to owning primary. Cross-campus registration breaks that boundary: either constrain scope, centralize student coordination, or pay for distributed consistency. Keep eligibility as versioned policy and audit outcomes; security and privacy by tenant. 
Tradeoff summary: row locks are simple and robust but serialize hot resources; optimistic compare-and-swap can work at low contention but retries amplify load under high contention and student conflicts still need coordination; serializable isolation can avoid hand-coded locks if correctly retried but overhead and aborts must be measured; ordered durable queue/actor improves admission control but adds latency, storage, failover and cross-resource coordination. A cache is never the source of truth for seat allocation. Choose baseline on measured load and invariants, not technology labels.

## 7. Interviewer follow-ups (ask one at a time)
1. How do you ensure two students cannot take the last seat?
2. What if the same student concurrently adds overlapping classes?
3. The client timed out after clicking enroll. What happens next?
4. What happens when a section has 10,000 requests per second?
5. Can a new arrival bypass a waiting student?
6. A student needs to swap lecture and lab together. What happens if one fills?
7. What can be stale during a database outage, and what must stop?
8. How would you measure whether students are treated fairly and capacity is correct?

Optional weekly subsystem: implement a transactional capacity allocator with idempotency and concurrent last-seat tests using a local database or explicit locking in a toy implementation. Define limits of the toy model. No extra homework required.

## 8. Rubric and reflection
Score each 0–5 using evidence, not confidence. Generic anchors: 0 absent; 1 major gaps; 2 partial baseline; 3 sound baseline with justified decisions; 4 handles concrete failures and scale; 5 adapts coherently to changed requirements with quantitative justification.
| Dimension | Evidence for a strong answer |
|---|---|
| Requirements | Distinguishes confirmed seat, waitlist policy, eligibility, scope and latency |
| Data model | Explicit student/section/term relationships, indexes and uniqueness; defines lifecycle |
| Architecture | End-to-end read/write flows and clear authority; simple initial deployment |
| Algorithmic efficiency | Identifies indexed lookups, overlap checks, bounded per-section work |
| Scale | Calculates peak rates, hot-section throughput, storage and measured bottleneck |
| Correctness/reliability | Atomic capacity and conflict invariants, retries, failover, promotion races |
| Tradeoffs | Compares locks, optimistic updates, queue/actor and policy consequences |
| Adaptability/communication | Explains assumptions, revises design under bundles/hotspots and challenges |
Target >=32/40, every category >=3 across three unseen mocks. Do not score a blank attempt. Record the exact missed invariant or unclear decision and revisit it in a later unseen prompt. A defensible alternative can earn full credit without matching this guide.
