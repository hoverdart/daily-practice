# Tuesday, December 1, 2026 — Java practice

| Level | Exercise | Focus | Time |
|---|---|---|---|
| Easy | Split Alternating Audit Chain | Linked lists, sentinels, pointer identity | 15–25 min |
| Medium | Smallest Diverse Recovery Block | Sliding window, frequency thresholds | 25–40 min |
| Hard/stretch | Minimum Relay Rating Within a Hop Budget | BFS, binary search on answer, bottleneck paths | 40–60 min |

## Adaptive rationale
Reviewed curriculum/cs61b.md, CONCEPTS.md, PROGRESS.md, all nine November 26, 27 and 30 attempt logs and the three October 5 completed attempts. PROGRESS is blank and the recent nine logs are unfilled. October 5: hashing 5/5 independently, sliding windows 2/5 with hints (frequency map and when to shrink), shortest paths 1/5 unfinished (graph recognition and APIs). Do not infer mastery from blank logs. Easy revisits linked-list references rather than another sorted-sequence exercise. Medium practices two independent frequency thresholds in a minimal window. Hard changes the graph objective from earliest arrival to a bottleneck subject to a hop budget; derive why BFS is the correct feasibility oracle, not ordinary additive Dijkstra.

## Run
From repository root: `python scripts/run_problem.py practice/2026-12-01-java/easy` (repeat for medium/hard). Or compile inside each directory: `javac Solution.java TestSolution.java && java TestSolution`. Starters intentionally throw. To validate references in temporary directories without modifying starters: `python scripts/check_reference.py practice/2026-12-01-java`.

Read the statement, derive a baseline and an invariant, implement, test, fill out attempt.md before reading reference/. The existing graphs/C++ guide is preserved.
