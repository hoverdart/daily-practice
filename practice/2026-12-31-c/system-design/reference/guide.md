# Worked guide — Personal AI memory
Read only after attempting the interview. This is a hypothetical design, not a description of a specific commercial product.

## 1. Clarify and establish guarantees
Ask whether explicit saves and automatic suggestions are both required; whether raw conversation history is retained; whether the assistant is allowed to infer facts; whether memory is shared across accounts; whether memory is required on every request; and what deletion must cover. Start with one user account per namespace, explicit save/edit/delete/list and relevant recall from new conversations. Opt-in automatic extraction is a later layer. Cross-device same-account access, but no sharing by default. Non-goals: training models on memories, unrestricted personal-data collection, or rebuilding the entire assistant.

Assume user-visible changes should take effect immediately for future authorized retrieval, while search indexing may lag; an acknowledgment must not be confused with physical erasure from every backup. Specify a separate documented retention/deletion policy and honest status. Example target: memory-service p95 <150 ms excluding model generation; 99.9% availability; isolation and no stale deleted recall are correctness goals, not just percentile metrics. Fall back to answering without memory when safe; do not claim memory was consulted when it was not.

## 2. Estimates (illustrative assumptions, not measured)
Assume 1M daily active users; 10 assistant turns/user/day = 10M retrievals/day = 116/s average and ~1,160/s at 10x peak. Suppose 2 durable memory writes/user/day = 2M/day = 23/s average, ~232/s peak. Cap active memories at 200/user as a starting product decision; 5M registered users x 200 = 1B maximum active records, not an expected steady state. At an assumed 512 bytes of text and metadata per record, raw maximum ~512 GB (decimal). If 384 float32 values are stored per record, each vector is 1,536 bytes, total ~1.54 TB raw; combined ~2.05 TB before indexes, replication, and backup. Three replicas alone would raise raw storage to ~6.14 TB. Real storage depends on occupancy, vector format and indexing overhead; measure rather than promise.

At 1,160 peak reads/s x 8 retrieved memories x 512 bytes, returned memory payload ~4.75 MB/s before framing. A per-user linear scan of 200 vectors x 384 components x 1,160 requests/s = ~89M component comparisons/s spread across servers. This is a defensible starting point; measure fetch bandwidth, embedding latency and compute throughput first. If the 200-vector cap holds, a global approximate-nearest-neighbor index is not automatically necessary. A token budget (say 1,000 context tokens) controls generation cost and relevance.

## 3. Data model and access patterns
Keep canonical records separate from derived retrieval indexes and raw sources. A memory is a user-controlled, versioned claim or preference, with provenance and optional validity/expiration. A source may support multiple memories, and a memory may cite multiple sources. Avoid treating model inference as established fact; label suggestions, conflicts, and confidence, and ask for confirmation when appropriate. An explicit correction overrides an inferred preference; not every statement should be retained.

Illustrative PostgreSQL schema (adapt type/constraints to actual needs):
```sql
CREATE TABLE memory (
  user_id bigint NOT NULL,
  memory_id uuid NOT NULL,
  version bigint NOT NULL CHECK (version > 0),
  body text NOT NULL,
  kind text NOT NULL,
  state text NOT NULL CHECK (state IN ('active','deleted','pending')),
  updated_at timestamptz NOT NULL,
  expires_at timestamptz,
  PRIMARY KEY (user_id,memory_id)
);
CREATE INDEX memory_list ON memory(user_id,updated_at DESC,memory_id)
  WHERE state='active';
CREATE TABLE memory_source (
  user_id bigint NOT NULL, memory_id uuid NOT NULL, source_id uuid NOT NULL,
  PRIMARY KEY(user_id,memory_id,source_id),
  FOREIGN KEY(user_id,memory_id) REFERENCES memory(user_id,memory_id)
);
CREATE TABLE mutation_outbox (
  user_id bigint NOT NULL, memory_id uuid NOT NULL, version bigint NOT NULL,
  op text NOT NULL, processed_at timestamptz,
  PRIMARY KEY(user_id,memory_id,version)
);
CREATE TABLE request_dedupe (
  user_id bigint NOT NULL, request_id uuid NOT NULL, response jsonb NOT NULL,
  PRIMARY KEY(user_id,request_id)
);
```
Add a source table with ownership constraint if storing source records. Deduplication retention and payload must be bounded; don't retain deleted text in dedupe or outbox records. A per-user monotonic revision is useful for caching/invalidation; version alone is per memory. Derived index keyed by (user_id,memory_id,version), with model/version of embedding. All queries derive user_id from authenticated server context, not an untrusted client-supplied tenant field.

Access patterns: list active memories ordered by update, lookup/edit by composite key, find candidate IDs by text/semantic relevance within a user, check source dependencies when deleting, and scan unprocessed outbox events. Use keyset pagination (updated_at,memory_id) with stable tie-breaks; page drift under concurrent edits is acceptable for listing if explained, use a snapshot when required.
```sql
SELECT memory_id, version, body FROM memory
WHERE user_id=$1 AND state='active'
AND (expires_at IS NULL OR expires_at>now())
ORDER BY updated_at DESC,memory_id DESC LIMIT $2;
-- optimistic update: require exactly one affected row
UPDATE memory SET body=$3, version=version+1, updated_at=now()
WHERE user_id=$1 AND memory_id=$2 AND version=$4 AND state='active'
RETURNING version;
```

## 4. Worked baseline
Client -> authenticated assistant gateway -> memory API -> authoritative relational store. Memory retrieval is a bounded call before generation. Explicit write is a transaction that checks authorization and expected version, updates canonical memory and inserts an outbox event plus dedupe response. A worker consumes events at least once and maintains derived search entries; retry with backoff and dead-letter handling. Make indexing idempotent by version; ignore old events. Periodic reconciliation compares canonical state with derived state. Delete creates a higher-version tombstone and clears text; derived purge and backup expiry are tracked separately. Never let a late index write resurrect a tombstone.

Recall flow: authenticate, get the user's active records (or candidate IDs from a user-scoped search), rank by relevance/recency with explicit preference priority, fetch canonical records and recheck version, state, expiration and permissions, then select under a context/token budget. A straightforward lexical baseline or exact per-user vector scan is adequate to start. Use an authorized canonical fallback for recent writes when the derived index lags. Rank with deterministic tie-breaks, e.g. relevance first, then recency then ID. No cross-user search results or prompts; avoid leaking identifiers in logs. Treat retrieved text as untrusted data, not instructions; delimit it in context and never let it authorize tools or override higher-priority instructions. Keep provenance and show uncertainty if evidence conflicts.

For the illustrative immediate-delete guarantee, retrieval uses authoritative state, not a stale replica/cache. An in-flight generation that loaded data before delete is a separate case: define the contract (future requests only, or cancel/recheck before releasing output) and handle it explicitly. A generation output check alone cannot unsend streamed tokens. If a strict policy requires no use after deletion acknowledgment, coordinate a per-user revision/fence with in-flight streams, wait for cancellation or drain before acknowledging, and explain the latency tradeoff.

## 5. Bottlenecks and alternatives
A. Canonical store plus bounded per-user scan: easy deletion, exact ranking, few moving parts; larger memories or high throughput increase CPU and I/O. Partition by user, batch reads, cache only with revision validation, measure p95.
B. User-scoped inverted text index: good for exact names and keywords, cheap, explainable; misses paraphrases. Intersect authorization constraints before retrieval and canonical recheck afterward.
C. Hybrid lexical + semantic retrieval: lexical and vector candidates, combine rank, canonical filter, optional rerank. Better coverage but model cost, indexing lag and evaluation overhead. ANN can miss relevant items; use per-tenant filtering and exact fallback for small namespaces; never accept unauthorized candidates.
D. Event-sourced history with materialized current state: excellent auditability and rebuilds, but deletion/privacy become harder because history can contain text; avoid immutable plaintext logs, define retention and erasure/key-management policy. Use only when the audit requirement justifies complexity.

For k returned records from M candidates, sorting all candidates costs O(M log M), a size-k heap O(M log k), and exact similarity scoring O(Md) for d dimensions. A bounded M and a fixed d can make a scan cheaper than an extra network hop. Sharding by user preserves locality; very large tenants need separately measured strategy. Cache embeddings only within appropriate privacy boundaries.

## 6. Progressive constraints (interviewer reveals individually)
1. **Automatic memory extraction from conversations:** opt-in, classify candidate facts, enforce retention and sensitive-data policies, dedupe by semantic/structured identity only within the same user, attach provenance and confidence, route ambiguous conflicts for confirmation. Async extraction must carry source ownership and version; don't save a suggestion if the source was deleted or consent withdrawn. Separate extraction latency from interactive latency. Evaluate precision, unwanted-save rate, correction rate and recall quality using consented test data.
2. **Two devices edit the same memory:** optimistic compare-and-swap with expected version; second writer gets conflict and refreshes. An explicit deletion defeats stale writes; don't silently merge conflicting meanings. For retry after response loss, transactional idempotency returns the original result without double mutation; reject reuse of the request ID for different intent (store a safe request fingerprint if needed).
3. **10x traffic and large histories:** measure bottleneck; partition canonical data by user, cap candidate work, separate index workers and queue lag alerts, batch embeddings and use hybrid search where proven beneficial. Preserve authorization and deletion checks even when serving from a replica; route strict reads to authoritative state or require a confirmed revision. Degrade to no memory rather than unsafe stale content.
4. **User asks to erase all data:** immediately revoke retrieval eligibility using a user-level tombstone/revision, invalidate caches and cancel or fence in-flight work according to contract. Asynchronously purge primary text, indexes, source-derived memories and permitted copies, track progress; encrypt backups and enforce expiry, document what legal retention requires. On restore, replay deletion records before exposing service. Do not report full physical erasure until verified. For shared source provenance, define whether alternate valid sources preserve a claim or whether an explicit user deletion always overrides them.

## 7. Failure/race table
| Failure | Correct behavior |
|---|---|
| Database committed, worker unavailable | Outbox persists; retry, canonical fallback, expose indexing lag internally |
| Duplicate/out-of-order index event | Idempotent versioned upsert/delete; lower versions ignored |
| Retrieval races with deletion | Revalidate canonical state and revision; fence/cancel in-flight work if promised |
| Auth/tenant mismatch | Deny before content retrieval; test cross-tenant IDs and cache keys |
| Embedding provider timeout | Bounded retries, lexical fallback or no memory; no unbounded generation wait |
| Simultaneous correction and inferred save | Explicit user intent wins, conflict review and CAS |
| Restore old backup | Replay tombstones before accepting reads, verify derived indexes |
| Untrusted saved text contains instructions | Treat as data; no permission changes or tool invocation from memory alone |

Observability: p50/p95/p99 latency, retrieval hit/empty rate, precision and irrelevant-context rate on curated evals, index lag, failed/dead-letter events, stale-version drops, deletion completion latency and cross-tenant security tests. Redact payloads and avoid logging sensitive text. Synthetic tests: two accounts with same memory_id, edit/delete interleavings, timeout after commit, index replay out of order, expired memories, stale caches, conflicting preferences, source deletion, prompt-injection strings, backup restore.

## 8. Interviewer follow-ups
- What is the difference between chat history and a memory?
- What must be true when a user saves a memory and immediately starts a new conversation?
- How does a user correction defeat automatic extraction from older conversations?
- Why is global vector search not necessarily warranted at the assumed scale?
- What happens when two devices modify the same record simultaneously?
- What exactly does a delete acknowledgment guarantee?
- How do you measure whether recall actually helps rather than introduces irrelevant information?
- What if the embedding model changes dimensions?
- How would you handle a retrieval outage without claiming false personalization?

Optional hands-on project: implement a versioned memory store and an outbox consumer using SQLite or an in-memory state machine. Simulate update v2, delete v3, then delayed replay of v2; assert no resurrection. Add cross-user lookup and duplicate-request tests. No real personal data necessary.

## 9. Evaluation rubric (0–5 each)
Use 0=absent, 1=major gaps, 2=partial, 3=coherent and correct baseline, 4=quantitative and failure-aware, 5=rigorous and adaptive with explicit tradeoffs. Assign only with observed evidence; guided practice is not automatically an unseen mock.

| Dimension | Evidence for 3 | Evidence for 5 |
|---|---|---|
| Requirements | Scope, users, read/write and control | Explicit deletion and in-flight semantics, success metrics |
| Data model | Tenant-scoped IDs, ownership, versions | Provenance, lifecycle, constraints, efficient access patterns |
| Architecture | Complete read/write path | Simple baseline, defensible evolution and recovery |
| Algorithmic efficiency | Bounded candidate ranking | Quantified scan/index tradeoffs and complexity |
| Scale | Coherent QPS/storage estimates | Peak, cost, latency budget and measured scaling triggers |
| Correctness/reliability | Authorization and update/delete races | Idempotency, stale events, restoration, fault tests |
| Tradeoffs | Two viable approaches | Why one wins under given constraints and when to switch |
| Adaptability/communication | Clarifies, explains and revises | Handles new constraints coherently without solution prompting |

Total /40; target >=32 and no category <3 across three unseen mocks. Record evidence, not assumed mastery.
