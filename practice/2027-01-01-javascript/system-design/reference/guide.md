# Social network — worked interview guide
Read only after a genuine attempt. This is a hypothetical design, not a description of any company's internal systems. All numbers below are illustrative interview assumptions, not measured facts.

## 1. Clarify before choosing technology
Assume one-way follows, text posts, reverse-chronological home feed, private accounts requiring approval, unfollow/block, delete, and pagination. Exclude ranking, media uploads, direct messaging and global search initially. Clarify who can view private posts, what happens to existing follows on block, whether a deleted post must disappear immediately, read-your-writes, and whether a new follower sees historical posts. Example goals: p95 feed under 300 ms, accepted writes under 200 ms, feed freshness within 5 s for normal public posts; authorization enforced on each read, not eventual. Explicitly agree on semantics of in-flight responses and outage behavior. Assume 99.9% availability target (about 43.2 minutes per 30 days).

## 2. Quantitative workload
Assume 1M daily active users, 20 feed requests and 2 posts per active user per day, peak 10x mean, 100 mean followers (heavy tail), 20 items per page. 20M reads/day / 86,400 ≈ 231/s mean, 2,315/s peak. 2M posts/day / 86,400 ≈ 23/s mean, 232/s peak. At 1 KB per post, 2 GB/day or 60 GB/30 days before indexes/replication. A 20 KB response yields 400 GB/day outbound, about 4.63 MB/s mean and 46.3 MB/s peak. Push fan-out at mean 100 followers yields 200M candidate feed entries/day (~2,315/s mean, 23,150/s peak); 32 raw bytes/entry implies 6.4 GB/day, 192 GB for 30 days, before storage overhead. Multiplying means assumes post frequency and follower count are independent: use observed weighted distribution and peak bursts in real design. One 1M-follower post can create a million entries immediately; average capacity does not bound tail latency. If 5M users each follow 100 accounts, 500M edges; at 32 bytes each 16 GB raw excluding indexes and replication. Use estimates to identify pressure, not to pretend hardware requirements are known.

## 3. Simple viable baseline
Client -> API/auth -> application service -> relational primary with replicas as needed. Store authoritative users, directed follows, blocks, posts and visibility. On post creation, check auth, write post in a transaction and return immutable post ID. Feed read: identify accepted follows, select visible posts in reverse chronological order, include own posts, then return a cursor. At small scale a single database is a reasonable choice; avoid a distributed architecture until the workload warrants it. Measure query plan, p95, connection saturation and follower skew. Write/read APIs can be POST /posts (idempotency key), DELETE /posts/{id}, PUT/DELETE /follows/{author}, PUT /blocks/{user}, GET /feed?cursor=...&limit=20. Authenticate the acting user from session, never trust caller-supplied owner. Validate limits.

## 4. Example data model (PostgreSQL-style SQL)
```sql
CREATE TABLE users (
 id bigint PRIMARY KEY,
 private boolean NOT NULL DEFAULT false
);
CREATE TABLE follows (
 follower bigint REFERENCES users(id),
 followed bigint REFERENCES users(id),
 state text NOT NULL CHECK (state IN ('pending','accepted')),
 PRIMARY KEY(follower,followed),
 CHECK(follower<>followed)
);
CREATE INDEX follows_reverse ON follows(followed,follower)
 WHERE state='accepted';
CREATE TABLE blocks (
 blocker bigint REFERENCES users(id),
 blocked bigint REFERENCES users(id),
 PRIMARY KEY(blocker,blocked),
 CHECK(blocker<>blocked)
);
CREATE TABLE posts (
 id bigint PRIMARY KEY,
 author bigint NOT NULL REFERENCES users(id),
 created_at timestamptz NOT NULL,
 body text NOT NULL,
 deleted boolean NOT NULL DEFAULT false
);
CREATE INDEX posts_author_time ON posts(author,created_at DESC,id DESC)
 WHERE NOT deleted;
CREATE TABLE request_dedup (
 actor bigint REFERENCES users(id),
 key text, post_id bigint NOT NULL REFERENCES posts(id),
 PRIMARY KEY(actor,key)
);
CREATE TABLE outbox (
 event_id bigint PRIMARY KEY, aggregate_id bigint NOT NULL,
 version bigint NOT NULL, kind text NOT NULL, payload jsonb NOT NULL,
 published_at timestamptz
);
CREATE INDEX pending_outbox ON outbox(event_id) WHERE published_at IS NULL;
CREATE TABLE feed_candidates (
 viewer bigint REFERENCES users(id),
 post_id bigint REFERENCES posts(id),
 created_at timestamptz NOT NULL,
 PRIMARY KEY(viewer,post_id)
);
CREATE INDEX feed_order ON feed_candidates(viewer,created_at DESC,post_id DESC);
```
Feed query baseline: viewer is authenticated, cursor contains last (created_at,id); omit cursor predicate for first page. This example assumes only own and accepted-follow posts enter home feed, and no block in either direction permits access:
```sql
SELECT p.id,p.author,p.created_at,p.body
FROM posts p
WHERE NOT p.deleted
 AND (p.author=:viewer OR EXISTS (
   SELECT 1 FROM follows f WHERE f.follower=:viewer
   AND f.followed=p.author AND f.state='accepted'))
 AND NOT EXISTS (
   SELECT 1 FROM blocks b WHERE
   (b.blocker=:viewer AND b.blocked=p.author) OR
   (b.blocker=p.author AND b.blocked=:viewer))
 AND (p.created_at,p.id)<(:cursor_time,:cursor_id)
ORDER BY p.created_at DESC,p.id DESC LIMIT 20;
```
Query plans may scan too many rows; at moderate scale fetch bounded recent lists per author and merge, using the author/time index. A cursor with tie-breaking ID avoids unstable offset paging; it is not a snapshot. New posts above cursor appear on refresh; define whether backdated inserts or deletes cause gaps. If snapshots required, use server-issued cutoff plus immutable ordering keys; authorization still uses current state.

## 5. Progressive constraints: ask one at a time in mock
1. Read-heavy traffic and p95 goal: precompute feed candidates via transactional outbox, durable queue, workers writing unique (viewer,post_id). Post and outbox written atomically; publish at least once and dedupe. Feed reads scan viewer/time index, hydrate posts in batch and verify authoritative permissions/deletion; refill if candidates filtered. Cache candidates rather than authorization decisions; invalidate and bound stale state. Read own posts directly while fan-out catches up.
2. Celebrity post: hybrid fan-out. Push ordinary authors, pull high-degree authors at read, merge sorted lists (k-way heap O((k+L) log k) for k nonempty streams and L output, with heapify O(k); network fetch cost separate). Deduplicate post IDs. Threshold based on measured follower activity and write amplification, not magic numbers. Batch, rate limit, partition by viewer and chunk follower scans with keyset checkpoints; use queue lag metrics. For a 1M-follower post at 10k writes/sec a naive fan-out alone takes >=100s if capacity is dedicated. Consider only active followers for precompute; define completeness.
3. Unfollow, privacy changes and block race: authoritative relationship state and post tombstones are checked at response construction. Serialize block/follow mutations on a canonical user-pair lock or transaction, and prohibit creating accepted follows if a block exists. New follower visibility uses read path backfill with policy-defined horizon. Block or deletion invalidates caches and asynchronously removes candidates; cleanup is not authorization. Read from primary/linearizable authorization source, fail closed if unavailable. A response already authorized before mutation may be in flight; define linearization semantics and explain that already delivered data cannot be recalled. Versioned events prevent a delayed create/follow from resurrecting state. An authorization check and payload read need a consistent policy snapshot or revalidation at delivery boundary.
4. Multi-region and failures: start with home-region writes and regional read caches. Define read-your-writes via version/watermark or primary fallback. Region failover requires fencing old writer to prevent split brain; quorum/global database is an alternative with WAN latency. Keep privacy-sensitive reads strongly authorized even if public feeds stale. Backpressure, dead-letter queue for poison events, replay outbox from checkpoint, reconcile missing candidates. Measure replication lag, fan-out age, candidate miss rate, permission-denial errors, and p95/p99 per cohort.

## 6. Compare defensible architectures
- Pull on read: simplest, fresh graph and low write amplification; expensive for many follows/high read volume. Good for small workloads and inactive audiences.
- Push on write: cheap predictable reads, but writes scale with weighted follower distribution; candidate storage and eventual freshness. Must not rely on feed rows for permission.
- Hybrid: limits celebrity fan-out and balances read/write costs; more operational complexity, dedupe, transitions and hot-author cache pressure.
- Ranked feed: separate bounded candidate retrieval from scoring; maintain freshness and safety constraints; scoring CPU and quality evaluation become bottlenecks. Not required unless interviewer asks. A graph database may help multi-hop discovery but does not automatically solve feed reads or authorization; relational indexed edges are sufficient initially.

## 7. Correctness, failures and testing
Invariants: unique follow edges, explicit pending vs accepted, no accepted relation across a blocked pair, no deleted or currently forbidden post in newly authorized results, deduplicated visible results, deterministic ordering within a request. For duplicate post requests, lock idempotency key or use unique insertion with transaction retry, persist canonical response, reject key reuse with different request body (add request hash in production). Crash between DB commit and queue publish: outbox relay retries. Crash after writing candidates before acknowledging: unique key makes reprocessing safe. Delete before old fan-out finishes: tombstone/version checked during hydration, reconciliation removes stale rows. Partial fan-out: checkpoint batches, retry; don't claim full delivery until all required batches acknowledged. Cache outage: degrade to bounded direct read or explicit unavailable response, never leak private posts. Tests: concurrent block/follow, duplicate post key, delete during fan-out, out-of-order event replay, empty feed, same timestamp paging, high-degree burst, worker restart and region failover. Privacy policies must cover backup retention and logs; logical deletion is not immediate physical erasure.

## 8. Interviewer follow-ups
What is the minimum product? What is the exact visibility policy? How does the cursor behave if new posts arrive? How do you quantify fan-out with skew? How do you prevent a stale cache from leaking private content? What if the queue delivers twice? How does a new follower see old posts? What happens on failover? What metric tells you the hybrid threshold should change? What would you remove to deliver an MVP in a week?

## 9. Optional implementation (one subsystem only)
Build an in-memory candidate feed service with post/follow/block/delete operations, outbox event replay and cursor pagination. Seed a deterministic workload including one hot author. Test duplicate/out-of-order delivery, blocked or deleted candidates, same-timestamp ordering and bounded pages. Compare push and pull using counts of reads/writes and measured local timing; do not extrapolate to production without evidence.

## 10. Evaluation rubric
Score 0–5 each with evidence: 0 absent, 1 major gaps, 2 partial/needs prompting, 3 coherent basic design, 4 robust with explicit constraints, 5 rigorous and adapts independently. Requirements: clarifies visibility/scope and SLOs; data model: keys/relationships/indexes and lifecycle; architecture: coherent baseline and flows; algorithmic efficiency: merge/fan-out complexity and skew; scale: sound arithmetic and bottleneck; correctness/reliability: privacy, retries, ordering and failures; tradeoffs: defensible alternatives and costs; adaptability/communication: revises under each changed constraint and explains why. Target >=32/40 and no category <3 across three unseen mocks. This guided mock does not automatically count. Leave unassessed without evidence.
