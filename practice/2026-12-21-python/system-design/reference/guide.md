# Day 1 review — URL shortener

**Stop here until you have made a genuine attempt.** This is a worked example, not the one correct design. Design from workload and invariants rather than naming products.

## 1. Requirements and assumptions
Ask: Is creation authenticated? Are links editable, custom, expiring, or private? What traffic and geography? Are click counts accurate billing data or approximate analytics? Is reuse allowed? What happens to abusive links? Who can delete? Distinguish public redirects from owner management.

Worked assumption: public GET redirects; authenticated create/manage; optional custom aliases; immutable destination for initial MVP except disabling; links last five years or until expiry; never reuse retired aliases; analytics best effort and out of critical path. Target p95 redirect service latency <50 ms within region (excluding client's internet and destination), create <200 ms, redirect availability 99.9% initially. These are proposed interview targets, not measured performance. Require uniqueness and durable acknowledgement; expiry/revocation correctness is more important than analytics completeness. Do not silently claim globally immediate revocation.

## 2. Estimate before scaling
Assume 1M new links/day, 100M redirects/day, peak multiplier 10, 365 days/year, five years.
- Write average = 1,000,000 / 86,400 = 11.6/s; peak ~116/s.
- Read average = 100,000,000 / 86,400 = 1,157/s; peak ~11,574/s; ratio 100:1.
- Five-year rows = 1M * 365 * 5 = 1.825B. At an assumed 500 bytes per row including metadata (not index/storage overhead), raw = 912.5 GB decimal. With three copies ~2.74 TB before indexes, backup, and overhead. Long URLs can raise this; measure length distribution. If policy retains tombstones indefinitely, estimate those separately.
- At assumed 500 bytes response traffic per redirect, 50 GB/day, ~0.58 MB/s average, ~5.8 MB/s peak (excludes protocol overhead). The service redirects; it does not proxy destination content.
- If retaining raw 100-byte click events for 30 days: 100M*100*30 = 300 GB raw; analytics must be separate.
- With a measured 95% cache hit ratio as a hypothetical target, origin read peak ~579/s rather than 11,574/s; skew and cache failure can change this dramatically.
- 99.9% availability allows roughly 43.2 minutes unavailability in a 30-day month. Define SLI as successful eligible requests divided by eligible requests; exclude legitimate 404/410 from infrastructure failures.

Start with one region and a durable store; size from load tests, not unverified database QPS claims.

## 3. Entities, invariants, access patterns
Link: slug (unique, canonical case-sensitive ASCII), destination, owner_id, created_at, expires_at, disabled_at. Owner has many links. An idempotency record maps (owner, request key) to request hash and result. Event (event_id, slug, event time) optionally records a click. Tombstones preserve allocation policy. Main accesses: point lookup by slug on redirect; insert with unique constraint; list owner links ordered by creation; expire/disable; asynchronous aggregation by slug/time. Avoid full scans for interactive requests.

Illustrative PostgreSQL-style schema (UTC timestamps):
```sql
CREATE TABLE links (
 slug text PRIMARY KEY,
 owner_id bigint NOT NULL,
 destination text NOT NULL,
 created_at timestamptz NOT NULL DEFAULT now(),
 expires_at timestamptz,
 disabled_at timestamptz,
 CHECK (expires_at IS NULL OR expires_at > created_at)
);
CREATE INDEX links_owner_time ON links(owner_id, created_at DESC, slug DESC);
CREATE TABLE create_requests (
 owner_id bigint NOT NULL, request_key text NOT NULL,
 request_hash text NOT NULL, slug text REFERENCES links(slug),
 PRIMARY KEY(owner_id, request_key)
);
SELECT destination, expires_at, disabled_at FROM links WHERE slug = $1;
SELECT slug, destination, created_at FROM links
 WHERE owner_id = $1 AND (created_at,slug) < ($2,$3)
 ORDER BY created_at DESC,slug DESC LIMIT 50;
```
Use cursor pagination; first page omits cursor condition. Enforce slug alphabet/length, case semantics, auth, URL length and schemes at boundary. Use parameterized queries. Slug point lookup B-tree O(log N) comparisons; hash index/KV offers other tradeoffs. Indexes improve lookup but add writes and storage. An expiry index is only needed if background expiry scans are required; expired rows can remain as tombstones. Do not create an index on every field.

## 4. Baseline and APIs
```text
client -> stateless service -> durable link database
                           -> optional bounded cache
                           -> async click event pipeline (later)
owner dashboard -> authenticated management endpoints -> same store
```
Start with one application and a relational store. POST /links with destination, optional alias, expiry and idempotency key; return 201 + slug and short URL. GET /{slug} checks expiry/disabled then returns a temporary redirect with Location; 404 unknown, 410 retired (or 404 uniformly if privacy demands); 503 for unavailable store rather than fabricating unknown. PATCH or DELETE /links/{slug} owner-only disables, with audit. GET /me/links lists owner data. Separate reserved system route namespace from slugs. Rate-limit abusive creation and bound destination length; allow only http/https and validate URLs. Redirecting alone need not fetch remote URLs; if preview or scanning fetches destinations, isolate network access to prevent SSRF. Protect secrets and personal data, do not log full sensitive URL query strings by default.

HTTP semantics: 302 works for a GET-only short-link service, 307 explicitly preserves the method if methods beyond GET/HEAD are accepted; 301/308 indicate permanence and can complicate changes. Choose explicit Cache-Control for revocation requirements rather than relying on default behavior. Reference: [RFC 9110 section 15.4](https://www.rfc-editor.org/rfc/rfc9110.html#name-redirection-3xx) and [RFC 9111](https://www.rfc-editor.org/rfc/rfc9111.html). For MVP use 302 with no-store on client responses if rapid revocation matters. Server-side caching is a separate decision.

## 5. Allocate aliases: compare alternatives
A base62 alphabet gives 62^7 = 3,521,614,606,208 possibilities. Seven random characters give occupancy 1.825B/3.522T ~0.000518 (0.052%) at the assumed total; a random uniform new draw at that occupancy has that approximate collision probability, not the probability of any collision over all allocations. Birthday effects mean collisions WILL occur at scale. Use secure random when guessability matters, unique insertion + retry on conflict, cap retries and monitor. Seven chars are not an authorization boundary; private links need authentication or sufficiently high-entropy tokens.

Alternatives: incrementing integer encoded base62 is compact and collision-free with one sequence, but predictable and requires allocation coordination across writers. Allocate disjoint ID blocks or region prefixes for scale, accepting gaps and reduced namespace. Hashing destination offers deduplication but conflates ownership/expiry and truncated hashes collide; only do if requirements define canonicalization and sharing. Custom aliases require conditional insert; return 409 on conflict. No check-then-insert race.

## 6. Creation and redirect correctness
Creation transaction: insert or lock idempotency record for (owner,key); if same hash and a completed result exists, return it; if different hash, reject; otherwise insert link with unique slug, retry random collision using savepoint or fresh transaction; record result in same transaction, commit before replying. Concurrent same-key requests must serialize and return same result. A crash after commit before response is safe to retry; before commit rolls back. Expire idempotency records only after documented retry horizon.

Redirect path: validate slug; look up record; check expires_at and disabled_at against defined clock semantics; send redirect or appropriate error. Do not increment a global counter synchronously. An append-only event may be dropped under overload if analytics is explicitly best effort. If counts require stronger guarantees, durable events, stable event IDs, deduplication and reconciliation matter; do not claim exactly-once end-to-end. Distinguish one HTTP request from one human click.

Failure cases:
- Two users claim same custom alias: unique constraint admits one, other gets conflict.
- Cache stores old active row after concurrent disable: even deleting cache after commit has a stale-fill race. With a bounded staleness contract use TTL (capped by expiry), invalidation, version-aware fills; on strict revocation use authoritative check on every redirect or coherent version protocol; during partition fail closed for strict policy.
- Read replica lag causes immediate 404 after create: read primary on miss for read-after-create, or route session to primary; negative-cache only briefly or not at all.
- Primary outage: replicas and tested failover, define RPO/RTO, distinguish acknowledged durability from async replication loss. Restore drills, alerts, backups and bounded retries with jitter.
- Expiry boundary: check timestamp on every serving path; background cleanup is storage maintenance, not enforcement.
- Cache outage: circuit break and shed load, cap origin concurrency; test miss storms.
- Hot slug: request coalescing, replicas, local bounded caches or CDN if consistency allows. Hash partitioning alone doesn't solve a single hot key.
- Abuse: destination phishing, enumeration, rate-limit per identity/IP, report/remove, preserve privacy; security and moderation policies are part of requirements.

## 7. Progressive constraint changes (answer before reading each suggestion)
A. Tenfold reads and 1% writes relative to current volume. First measure latency distribution, hit rate, queue depth and origin saturation. Add read cache (cache-aside) with TTL/invalidation and request coalescing, then replicas if needed. With 95% hit at new read peak ~115,740/s, origin ~5,787/s; validate by load test. If cache fails, origin may see full demand, so graceful degradation matters.

B. One celebrity slug accounts for 40% of requests. Replicate popular immutable records near users, jitter TTL, coalesce refreshes, avoid routing analytics synchronously to a single partition. Edge caching may conflict with revocation guarantees; negotiate bounded staleness or pay for authoritative checks.

C. Billion-row database becomes too costly. Partition by hash(slug) for point lookup; route by stable mapping, plan resharding and migration without losing uniqueness. Owner list query is no longer colocated: maintain separate owner index/materialized view with repair, or use a separate owner-oriented table and consistency plan. A distributed KV store is defensible if primary access is point lookups; a relational store is defensible for transactions and owner queries. Discuss dual-write failure; use transactional outbox or CDC for secondary index with lag visibility.

D. Multi-region creation and reads. Single writer with regional replicas simplifies uniqueness but adds distant write latency; active-active random generated aliases need global conditional uniqueness or disjoint namespaces, and custom aliases need a global coordination decision. For strict global revocation under network partition, cannot promise both always-available redirects and linearizable revocation; specify fail-closed vs bounded stale policy explicitly.

E. Analytics becomes financial-grade. Separate click ingestion into durable queue with stable event ID and at-least-once delivery; idempotent consumer/unique event ID, replay, watermark for late events, reconciliation and retention. Define precise billing event semantics and privacy. If durable ingest must precede acknowledgement, latency and availability tradeoffs change.

F. Product allows destination edits and immediate disabling. Add version and authorized compare-and-set, audit, and serving consistency. Cache invalidation isn't magic; show race timeline and how policy handles it. Avoid permanent redirects and long client cache TTLs if mutable.

## 8. Multiple defensible starting points
- Simple SQL application: strongest simplicity and constraints at moderate load, easy owner queries; vertical scale limits and eventual partitioning work.
- KV point lookup plus separate ownership index: natural for high-volume reads and horizontal scale, more consistency/secondary-index work.
- Edge-heavy immutable redirect service: low latency and high hot-key tolerance; harder rapid revocation, privacy, and cache behavior.
Choose after clarifying consistency/scale; don't prescribe microservices for Day 1. A single process plus durable database can be correct, then grow based on measured bottlenecks.

## 9. Optional weekly implementation
Implement a small allocator in a local database with unique slug and idempotency constraint; use concurrent clients to test duplicate alias, same-key retries, simulated lost responses, and expired links. Record actual tests, not hypothetical throughput. This is optional, not an extra daily obligation.

## 10. Interview follow-ups (ask individually in a mock)
1. What is the exact uniqueness invariant, and where is it enforced?
2. What happens if the create response is lost after commit?
3. Estimate peak read load and memory if 1M hot mappings cost 500 bytes each (~500 MB raw).
4. Show a race where cache invalidation alone fails.
5. What if management requires immediate global deletion during partition?
6. How would owner listing work after sharding by slug?
7. How would you test failover, hot keys, and retry storms?
8. What simplifications would you make for a team of two and 1,000 daily users?

## 11. Evaluation rubric (0–5 each; total /40)
Generic anchors: 0 no evidence, 1 major gaps, 2 partial with significant prompting, 3 coherent baseline with correct essentials, 4 justified tradeoffs and failure analysis, 5 handles changed requirements with quantitative and correctness reasoning. Do not grade until an actual attempt.
| Dimension | Evidence for 3 | Evidence for 5 |
|---|---|---|
| Requirements | core flows, stated scope and targets | clarifies lifecycle, semantics, priority under conflict |
| Data model | unique slug, owner, point lookup | access-driven indexes, idempotency, lifecycle and sharding implications |
| Architecture | working end-to-end baseline | measured scaling path, coherent boundaries and recovery |
| Algorithmic efficiency | efficient lookup and allocation | derives collision/lookup cost, identifies skew and alternatives |
| Scale | estimates reads/writes/storage | peaks, overhead, cache failure and sensitivity |
| Correctness/reliability | uniqueness and basic failures | race timelines, retry/expiry/partition guarantees |
| Tradeoffs | explains one alternative | compares multiple choices against constraints and operational cost |
| Adaptability/communication | clear assumptions and revises | leads discussion and changes design under new constraints |
Target 32/40 and no category below 3 on three unseen mocks. Track evidenced misses, not blanks. Today has no score until Shaurya attempts it.
