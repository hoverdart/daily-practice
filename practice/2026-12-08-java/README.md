# December 8, 2026 — Java

Exactly three exercises. Attempt each before reading reference/.

| Level | Problem | Focus | Time target |
|---|---|---|---|
| Easy | [Streaming Distinct Alert Threshold](easy/problem.md) | Bounded max-heap, HashSet | 15–25 min |
| Medium | [Exact Diversity Recovery Spans](medium/problem.md) | Sliding windows, exact-K counting, length restriction | 25–40 min |
| Hard | [Independent Backup Dispatch Route](hard/problem.md) | Dijkstra, reversed graph, all-optimal-edge filtering | 40–60 min |

## Adaptive rationale
Read curriculum/cs61b.md, CONCEPTS.md, PROGRESS.md, nine attempt logs from December 3, 4 and 7, and the October 5 assessments. The recent nine are blank, PROGRESS has no confidence scores, and October 5 records hashing 5/5 (independent), sliding windows 2/5 (hint), shortest paths 1/5 (unfinished). No new mastery is inferred. Easy revisits heap fluency, medium builds on quota windows but counts exactly K via two at-most passes, and hard reinforces graph reversal and shortest-path invariants with tied optimal paths. All are new scenarios relative to the recent sets. The existing review packet is not duplicated.

From the repository root, use `python scripts/run_problem.py practice/2026-12-08-java/easy` (or medium/hard). To validate references without changing starters: `python scripts/check_reference.py practice/2026-12-08-java`.

Tests: six fixed, 700 random, one stress (easy); eight fixed, 900 random, two stress (medium); nine fixed, 700 random, one stress (hard). Each randomized test uses an independent small-input oracle. Fill out attempt.md after attempting each exercise.
