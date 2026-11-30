# Monday, November 30, 2026 — Python practice

| Level | Exercise | Focus | Time |
|---|---|---|---|
| Easy | Shared Maintenance Slots | Two pointers, sorted intervals | 15–20 min |
| Medium | Length-Bounded Calibration Segments | Prefix sums, moving eligibility window, frequency map | 25–40 min |
| Hard/stretch | Earliest Delivery on a Scheduled Network | Time-dependent Dijkstra, FIFO edges, heapq | 40–60 min |

## Adaptive rationale
Reviewed curriculum/cs61b.md, CONCEPTS.md, PROGRESS.md, all nine November 25–27 attempts and the three October 5 completed attempts on the November 27 parent. PROGRESS remains blank; the nine recent logs are unfilled. October 5 recorded hashing 5/5 independently, sliding windows 2/5 with a hint (dictionary purpose and shrinking), shortest paths 1/5 unfinished (recognition and heapq syntax). Easy revisits sorted-sequence traversal instead of another tree or binary-search problem. Medium deliberately tests the boundary of ordinary sliding windows: signed readings make sum-based shrinking invalid, but a length-based window over prefix indices still supports frequency updates. Hard returns to Python heapq and introduces FIFO time-dependent relaxation after Friday's signed-weight graph. No improvement is inferred from blank logs.

## Run
From repository root: `python scripts/run_problem.py practice/2026-11-30-python/easy` (repeat for medium/hard). Or run `python tests.py` inside each problem directory. Starters intentionally raise NotImplementedError. To check reference solutions without editing starters: `python scripts/check_reference.py practice/2026-11-30-python`.

Read each problem, derive a brute-force baseline and invariant, implement, run tests, complete attempt.md, then review reference/. Tests use fixed examples, seeded independent oracles and large stress inputs. Existing graphs/C++ review guide is preserved.
