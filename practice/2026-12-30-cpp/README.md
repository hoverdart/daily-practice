# Day 8 — Wednesday, December 30, 2026 (C++17)

Week 2, session 3: tag/responder matching. No make-up obligations; all pre-reset unfinished exercises are retired, and history is preserved.

| Exercise | Budget |
|---|---:|
| [Repeat Alert Within Reach](easy/problem.md) | 15–20 min |
| [Handoff Repetition Budget](medium/problem.md) | 30–40 min |
| [Least Congested Relay](hard/problem.md) | Optional 30–45 min |
| [Tag/responder matching](system-design/problem.md) | 45–60 min |

Use solution.cpp and tests.cpp. From repository root run `python scripts/run_problem.py practice/2026-12-30-cpp/easy` (replace easy with medium or hard). Record actual attempts before opening reference/. The hard is optional.

## Adaptation
Reviewed README.md, PROGRESS.md, CONCEPTS.md, curriculum/cs61b.md, the eight December 28–29 coding/design attempt logs and the three October 5 coding assessments at parent commit 371b8506. Recent logs and PROGRESS.md supply no new learning evidence. Historical confidence: hashing 5/5 independent, sliding window 2/5 with hints (count-map bookkeeping), shortest paths 1/5 unfinished (graph/algorithm recognition). Current proficiency unassessed. The easy warms up indexed lookups, the medium isolates window count invariants, and the stretch asks you to rederive a graph path objective rather than blindly apply additive shortest paths. No completion or mastery is inferred.

Design: derive the system from users, workload, data relationships and guarantees. Start a Day 8 mock interview in chat if desired; you lead, interviewer asks one challenge at a time, solutions withheld until review. Score only with evidence. Long-term target: >=32/40, all categories >=3, across three unseen mocks.
