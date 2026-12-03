# Thursday, December 3, 2026 — C practice

| Level | Exercise | Focus | Time |
|---|---|---|---|
| Easy | Rotate the Maintenance Queue | In-place array reversal, modulo, pointers | 15–20 min |
| Medium | Double-Verified Audit Windows | Frequency arrays, window invariants, counting with length cap | 25–40 min |
| Hard/stretch | Cheapest Expedition with Limited Transfers | Bounded-hop shortest walks, signed weights, layered relaxation | 40–60 min |

## Adaptive rationale
Read curriculum/cs61b.md, CONCEPTS.md, PROGRESS.md, nine attempt logs from Nov 30–Dec 2 and three Oct 5 attempts on the Dec 2 branch. PROGRESS confidence fields and all nine recent logs are blank. Oct 5: hashing 5/5 independent; sliding windows 2/5 with hint (frequency bookkeeping); shortest paths 1/5 unfinished (algorithm recognition and heap APIs). No new mastery is inferred. Easy revisits array manipulation and modular indexing without a new data structure. Medium returns to frequency bookkeeping after yesterday's signed-prefix/deque problem, with a distinct counting objective. Hard contrasts yesterday's state-space Dijkstra with negative edges and a bounded number of transfers, using dynamic programming instead of a heap.

## Run
From the repository root: `python scripts/run_problem.py practice/2026-12-03-c/easy` (repeat for medium and hard). Or inside a problem folder: `cc -std=c11 -O2 -Wall -Wextra tests.c -o /tmp/practice-test && /tmp/practice-test`. Starters are intentionally incomplete. Validate references without editing starters: `python scripts/check_reference.py practice/2026-12-03-c`.

Fill attempt.md before looking at reference/. The existing graphs and C/C++ review guide is unchanged.

