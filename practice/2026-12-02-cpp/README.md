# Wednesday, December 2, 2026 — C++ practice

| Level | Exercise | Focus | Time |
|---|---|---|---|
| Easy | Live Alert Stack Spread | Stack invariants, prefix extrema, 64-bit arithmetic | 15–20 min |
| Medium | Shortest Signed Recovery Burst | Prefix sums, monotonic deque, signed input | 25–40 min |
| Hard/stretch | Fastest Alternating-Channel Dispatch | State-space Dijkstra, min-heaps, edge relaxation | 40–60 min |

## Adaptive rationale
Reviewed curriculum/cs61b.md, CONCEPTS.md, PROGRESS.md, all nine November 27, November 30 and December 1 attempt logs, and three completed October 5 attempts. The recent logs and PROGRESS confidence fields are blank. October 5: hashing 5/5 independently; sliding windows 2/5 with a hint (frequency bookkeeping and when to shrink); shortest paths 1/5 unfinished (graph recognition and heap APIs). No new mastery is inferred from blank logs. Easy revisits stacks and constant-time aggregate maintenance. Medium follows the November 30 signed-prefix problem with a different objective and teaches why a monotonic deque replaces ordinary sum-based shrinking. Hard follows yesterday's BFS feasibility problem with a genuine additive weighted shortest path, but requires expanding the vertex into a state containing the previous channel.

## Run
From repository root: `python scripts/run_problem.py practice/2026-12-02-cpp/easy` (repeat for medium/hard). Or inside each difficulty folder: `g++ -std=c++17 -O2 -Wall -Wextra tests.cpp -o /tmp/practice-test && /tmp/practice-test`. Starters intentionally throw until implemented. To validate references without editing starters: `python scripts/check_reference.py practice/2026-12-02-cpp`.

Read the problem, derive a baseline and an invariant, implement, test, and fill out attempt.md before opening reference/. The existing graphs and C/C++ review guide is preserved.
