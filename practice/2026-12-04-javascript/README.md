# Friday, December 4, 2026 — JavaScript interview practice

| Level | Exercise | Target | Time |
|---|---|---|---|
| Easy | Dispatch Prefix Census | Tries, prefix counts, Map | 15–25 min |
| Medium | Longest Deduplication Budget Window | Sliding windows, weighted frequency bookkeeping | 25–40 min |
| Hard/stretch | Backup Depot Coverage | Multi-source Dijkstra, distinct labels, heap | 40–65 min |

## Adaptive rationale
Reviewed curriculum/cs61b.md, CONCEPTS.md, PROGRESS.md, all nine December 1–3 attempt logs and the three completed October 5 logs on the December 3 parent. PROGRESS confidence fields and the nine recent logs are blank. October 5 recorded hashing 5/5 independently, sliding windows 2/5 with hints (frequency map and shrinking), and shortest paths 1/5 unfinished (graph recognition and priority queue API). No newer mastery is inferred. Easy revisits tries, a core CS61B topic not represented in the recent easy sets. Medium reinforces frequency transitions with a weighted budget and a tie-broken range, distinct from yesterday's counting task. Hard returns to nonnegative weighted graphs after bounded Bellman–Ford, practicing multi-source initialization and the distinction between source identity and distance.

## Run
From this day folder: `node easy/tests.js`, `node medium/tests.js`, `node hard/tests.js`. Starters intentionally throw until implemented. From the repository root, `python scripts/check_reference.py practice/2026-12-04-javascript` checks the reference implementations without modifying starters. The test suites have fixed cases, seeded independent oracles, and large stress cases. Complete attempt.md before opening reference/.

The existing review-guides/graphs-and-cpp-review.md has the same blob on main and the inherited branch and is intentionally not recreated.
