# Worked guide — tag/responder matching

Read only after an independent attempt. This is one hypothetical design, not an account of an actual service. Numbers are explicit interview assumptions, not measured benchmarks.

## 1. Clarify requirements first (0–10 min)
Ask whether users want suggestions, automatic assignment, or broadcast notifications; whether one or many responders may accept; whether tags are exact or semantic; whether request visibility is public or scoped; how availability and capacity work; and whether fairness, urgency, geographic location or language matter. Clarify whether an offer is merely an invitation or a reserved assignment.

For this baseline assume a community with requests tagged by a small controlled vocabulary, one successful responder per request, asynchronous invitations to up to five candidates per wave, voluntary acceptance, a responder's capacity of one active request, and expiration/retry. Hard filters: membership/visibility, active availability, required qualifications, opt-out/blocklist; soft preferences: overlap, recent work, waiting time. Support create/cancel, preferences and status updates, suggestions/offers, accept/decline, completion. Exclude free-text semantic similarity and billing initially. Aim for candidate generation p95 <200 ms and first offer within 5 s at agreed peak; no double assignment or capacity violation. Under heavy overload it is better to delay offers than silently violate eligibility.

## 2. Estimates (10–15 min)
Assume 1 million registered responders, 100k available at a typical instant, 10k tags, mean 10 tags/responder and 3/request. 200k requests/day = 2.31/s average, 100/s at peak (~43x average, assumed burst). Assume 1 million availability/preference updates/day = 11.6/s average, 200/s peak. Candidate search is 100/s peak, invitations up to 500/s peak before retries. 20 status reads per request -> 4M/day = 46/s average, assume 1k/s peak. At 1 KiB/request, raw request storage ~200 MB/day or 73 GB/year (decimal approximation). Five 200-byte offer records/request = 200 MB/day or 73 GB/year. Ten million responder-tag rows at assumed 40 B payload = 400 MB raw; indexes, row overhead, replicas and retention increase this, measure rather than claiming exact capacity. At 100/s * 3 tags * 1,000 postings (uniform toy estimate), 300k posting visits/s. A single hot tag with 300k responders can dominate; uniform assumptions break. If each offer notification carries 1 KiB, 500/s is ~0.5 MB/s payload before protocol overhead.

## 3. Entities and access patterns (15–30 min)
Canonical relational model. Requests belong to a community; responders have memberships and tags. Separate tag vocabulary from associations. Offers have an explicit lifecycle; assignments are authoritative. Use UTC timestamps, stable IDs, and version numbers for preference changes. Example PostgreSQL-flavored schema (abbreviated; production adds foreign keys, checks and membership/authorization tables):

```sql
CREATE TABLE responder (
  id bigint PRIMARY KEY, available boolean NOT NULL,
  active_count int NOT NULL CHECK(active_count BETWEEN 0 AND 1),
  last_assigned_at timestamptz, version bigint NOT NULL
);
CREATE TABLE responder_tag (
  community_id bigint NOT NULL, tag_id bigint NOT NULL,
  responder_id bigint NOT NULL REFERENCES responder(id),
  PRIMARY KEY(community_id,tag_id,responder_id)
);
CREATE INDEX responder_tags_by_user ON responder_tag(responder_id,community_id);
CREATE TABLE request (
  id bigint PRIMARY KEY, community_id bigint NOT NULL,
  requester_id bigint NOT NULL, status text NOT NULL,
  created_at timestamptz NOT NULL, version bigint NOT NULL
);
CREATE TABLE request_tag (
  request_id bigint REFERENCES request(id), tag_id bigint,
  PRIMARY KEY(request_id,tag_id)
);
CREATE TABLE offer (
  id bigint PRIMARY KEY, request_id bigint REFERENCES request(id),
  responder_id bigint REFERENCES responder(id), wave int NOT NULL,
  status text NOT NULL, expires_at timestamptz NOT NULL,
  UNIQUE(request_id,responder_id,wave)
);
CREATE INDEX offers_by_responder ON offer(responder_id,status,expires_at);
CREATE INDEX offers_by_expiry ON offer(status,expires_at);
CREATE TABLE assignment (
  request_id bigint PRIMARY KEY REFERENCES request(id),
  responder_id bigint REFERENCES responder(id),
  active boolean NOT NULL
);
CREATE UNIQUE INDEX one_active_assignment_per_responder
  ON assignment(responder_id) WHERE active;
```

Keep tag membership unique to avoid inflating overlap. Add request listing indexes on (community_id,status,created_at,id), membership/blocks tables and a transactional outbox with event ID and unique deduplication key. Use scoped idempotency keys for mutation requests.

Access patterns:
- Candidate retrieval by (community, request tags), then filter eligibility and rank.
- Responder inbox by responder/status/expiry, request status by ID, outstanding requests by community/status/time.
- Update tags atomically (delete removed, insert added), availability with version check; no need to scan every request.
- Accept/cancel/complete against canonical rows; offer delivery and analytics can be eventual.

Illustrative exact overlap query (assume tags already normalized; membership, qualification and block checks are additional mandatory predicates):

```sql
SELECT rt.responder_id, count(*) AS overlap
FROM request_tag qt
JOIN responder_tag rt ON rt.tag_id=qt.tag_id
JOIN request q ON q.id=qt.request_id AND q.community_id=rt.community_id
JOIN responder r ON r.id=rt.responder_id
WHERE qt.request_id=$1 AND r.available AND r.active_count=0
GROUP BY rt.responder_id
ORDER BY overlap DESC, rt.responder_id
LIMIT 5;
```

This is a starting retrieval query, not sufficient authorization. If filtering later, retrieve additional pages or use an exact eligible-candidate predicate; top five before filtering can miss all valid candidates. Required tags can be checked with count of distinct required matches equal to required tag count; union for any-match, intersection for all-match. Include stable ties and consider excluding requester, prior declines, blocked users and already-notified users.

## 4. Baseline and operation flows (30–40 min)
Client -> authenticated application -> relational primary. Start with one application service and a durable matching job table plus worker; no separate search cluster until evidence requires one. In a transaction create request + tags + outbox/job; return request ID. Worker leases job, re-reads current request, obtains eligible candidates, computes a transparent score, writes offers and notification outbox events transactionally while checking request is open. Delivery worker sends notifications with idempotency keys. Client can query status and accept/decline. Expiry worker drives new waves until assignment, cancel, or deadline; avoid an infinite retry loop.

Ranking example: hard eligibility first, weighted exact tag overlap, optionally time since last assignment, then stable ID. Normalize weights to prevent 30 tags automatically beating 2 relevant tags. A bounded heap yields O(C log K) top-K scoring across C unique candidates rather than sorting all O(C log C). Candidate map aggregation across P total postings is expected O(P) time, O(C) memory. For exact all-match sorted lists, start with rarest list and intersect; two-list merge O(a+b), or probe indexed membership. Compare latency vs recall when capping a hot posting list.

Accept flow: in a transaction lock request then responder in a consistent order (and offer in a documented order); re-read request status, offer ownership/expiry using authoritative DB time, responder current eligibility/availability/capacity, request visibility, and any changed tag rules. Conditional update request to assigned, insert assignment, increment active_count, mark winner and revoke others, insert outbox event. All commit or none. Unique request assignment and partial unique active-responder constraint are last lines of defense; handle uniqueness conflicts as business outcomes. A retry with the same idempotency key returns the stored response, not a second assignment. Complete/cancel release capacity exactly once with conditional active->inactive transition. If tags are mutable during acceptance, use compatible row locks/version checks so validation is part of the authoritative transaction. Do not require current soft ranking to remain unchanged.

## 5. Failure and race cases
- Two responders accept one request: request row lock/conditional state transition + unique assignment, one winner.
- One responder accepts two requests: lock responder and enforce capacity via unique active index; rollback losing operation.
- Cancellation races with accept: same request lock/state machine; define policy for cancelling assigned requests and releasing capacity.
- Expiry races: recheck offer expiry under transaction; sweeper cannot revoke a committed assignment.
- Worker crashes after job lease: bounded lease with fencing/version; retry job, dedupe offers by request/responder/wave, and ensure stale workers cannot publish a new wave for closed request.
- Notification sends then crashes: retry with stable event ID; external side effects may duplicate if provider lacks idempotency; client inbox remains canonical.
- Search index stale: suggestions may be stale; accepting revalidates authoritative state. Never leak private requests/tags via stale candidates or notifications. Recheck access on delivery too.
- Hot tag overload: bounded work per request, queue backpressure, age-aware prioritization, fair retries and visible pending status.
- Poison job: capped retries/dead-letter with alert, recover without losing canonical request.
- Privacy/deletion: scoped authorization, minimal notification text, expiry of contact details, audit access and purge indexes/outbox according to policy.

## 6. Progressive constraints (40–50 min; reveal individually)
A. Peak 10x: at 1,000 searches/s and 3,000 postings/search, about 3M visits/s even in uniform case. Measure query plans, CPU, lock contention and p95 queue age. Move reads to indexed projections or a read replica if staleness tolerated; scale workers separately; impose admission control and per-community quotas. Avoid copying all data to every worker.

B. A tag has 300k responders and 40% requests use it: at 100 requests/s, 40*300k=12M posting visits/s before other tags. Partition by community and bucket hot tags; maintain eligible postings, rank using a cheap first stage, then score a bounded pool. Exact ranking under caps is not guaranteed; measure recall vs exhaustive offline sample, fairness by tag and responder cohort. If exactness required use threshold/top-K retrieval with proof of upper bounds or pay scan cost.

C. Instant availability changes with multiple concurrent requests: separate candidate suggestion from transactional claim. Add responder version and event sequence to projections. For capacity >1 replace partial unique active index with a counter/slot table maintained transactionally; require 0<=active_count<=capacity, handle capacity reductions explicitly. Avoid distributed locks without fencing. If one very popular responder becomes hot, serialize claims per responder or limit invitations.

D. Require skill synonyms and semantic matching: canonicalize tags with aliases and explicit skill prerequisites; optionally add lexical/embedding candidate generation as a second-stage recall mechanism, then apply exact permission and qualification filters. Version models/indexes, evaluate labeled precision@K, recall, acceptance rate and subgroup fairness. Cost and latency depend on actual data; fall back to exact tags when inference unavailable. If fairness or coverage matters globally across simultaneous requests, consider maximum-weight bipartite matching in short batches (capacity via flow or slots); it can improve total score but adds delay, compute and fairness-policy questions. Greedy online dispatch may be acceptable with explicit tradeoffs.

## 7. Defensible alternatives
- Relational join and background jobs: simplest baseline, transactions and straightforward auditing; hot joins and contention may limit scale.
- Inverted posting index + canonical transaction store: fast candidate generation and independent scaling; eventual consistency, projection repair, extra infrastructure. For small universes, bitsets intersect quickly (O(U/word size) per dense tag) but sparse tags waste space.
- Direct responder pull/search: reduces notification load, gives responders control; requests may starve, needs freshness, prioritization and expiry. Hybrid push/pull for urgent requests.
- Batch matching optimizer: models requests and responders as a weighted bipartite graph, can enforce capacities and fairness policy; trade latency, model complexity and global synchronization for aggregate quality.

Choose based on measured workload, freshness, exactness and staffing, not on fashionable technology.

## 8. Interviewer follow-ups (50–60 min)
1. What is your definition of a qualified match vs a good suggestion?
2. Show a query plan for an all-required-tags request and explain indexes.
3. How do you avoid double assignment across two simultaneous accepts?
4. An offer was sent but the user opted out five seconds later; what happens?
5. A popular tag is 40% of all traffic. Quantify work and adapt.
6. How would you identify whether your ranking is unfair to new responders?
7. A projection misses an event and becomes permanently stale; how detect and rebuild?
8. How do you avoid notification spam while preventing old requests from starving?
9. What changes if matching must assign hundreds of requests simultaneously?

Operational signals: p50/p95/p99 candidate latency, queue age by community, time to first offer/accept, acceptance and expiry rates, eligibility rejection at claim, retries, outbox age, stale projection lag, allocation distribution, authorization violations (target zero). Test simultaneous accepts with a barrier, stale offer, retries before/after commit, cancellation, expiry, hot-tag load and event replay. Optional weekly subsystem: implement a small indexed candidate scorer plus a transactional claim endpoint with concurrency tests and a brute-force ranking oracle.

## 9. Evaluation (0–5 each)
Scale: 0 no evidence; 1 fragmentary; 2 partial with major gaps; 3 coherent with some gaps; 4 strong and justified; 5 independently rigorous under changed constraints. Do not score without actual attempt evidence.

| Category | Evidence for 3 | Evidence for 5 |
|---|---|---|
| Requirements | Scope and guarantees explicit | Prioritizes conflicts and renegotiates scope |
| Data model | IDs, relations, main constraints | Access-driven indexes, lifecycle, privacy, race constraints |
| Architecture | End-to-end operation paths | Simple baseline with justified evolution and recovery |
| Algorithmic efficiency | Candidate/ranking complexity | Quantifies skew, exactness, alternatives and recall |
| Scale | Estimates with units | Connects peak/retention to bottleneck and validates assumptions |
| Correctness/reliability | Identifies claim races and retries | Transaction invariants, idempotency, fencing, failure tests |
| Tradeoffs | Two approaches with costs | Chooses based on workload and explicit quality/consistency goals |
| Adaptability/communication | Clear reasoning and responds to a change | Revises coherently under multiple changes without losing invariants |

Target >=32/40, every category >=3, across three unseen mocks. This session is guided practice, not automatically an unseen mock. Record specific observed mistakes, not inferred mastery.
