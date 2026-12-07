# Monday, December 7, 2026 — Python practice

| Level | Exercise | Focus | Time |
|---|---|---|---|
| Easy | Live Workshop Clusters | Union-find, weighted quick union, path compression | 15–20 min |
| Medium | Per-Sensor Quota Windows | Sliding window, frequency maps, counting suffixes | 25–35 min |
| Hard/stretch | Mandatory Inspection Corridor | Forward/reverse Dijkstra, edge filtering, tie-breaking | 40–55 min |

## Adaptive rationale
Reviewed curriculum/cs61b.md, CONCEPTS.md, PROGRESS.md, all nine December 2–4 attempt logs and the three completed October 5 attempts. The nine recent logs and PROGRESS confidence table remain blank; do not infer mastery from them. October 5 recorded hashing 5/5 independently, sliding windows 2/5 with a hint (frequency-map meaning and shrinking), and shortest paths 1/5 unfinished (algorithm recognition and heapq API). Easy rotates back to CS61B disjoint sets. Medium isolates the original bookkeeping weakness using heterogeneous quotas, including zero caps and an explicit default, then counts all valid suffixes. Hard practices ordinary Dijkstra twice on different graph orientations rather than adding a complicated priority-queue state, then combines distances across exactly one special edge. This balances repetition with novelty. The existing graphs/C++ review packet is unchanged.

## Run
From repository root: `python scripts/run_problem.py practice/2026-12-07-python/easy` (repeat for medium/hard). Or run `python tests.py` inside each exercise. Starters intentionally raise NotImplementedError. To check references without replacing starters: `python scripts/check_reference.py practice/2026-12-07-python`.

Attempt each exercise, write down the invariant and complexity, run the tests, and fill attempt.md before opening reference/. The suites contain 2,200 seeded oracle comparisons, 22 fixed cases, and four stress cases.
