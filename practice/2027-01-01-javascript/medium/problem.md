# Budgeted Feed Segment
Medium · JavaScript · 30–40 minutes

A feed is represented by parallel arrays topics and costs. Find the maximum length of a contiguous segment in which all topic IDs are distinct and total cost is at most budget. Return 0 if no nonempty segment is feasible. Costs are nonnegative integers (zero allowed). Topic IDs are integers 0 through 1,000,000,000. Both arrays have equal length n, 0 <= n <= 200,000; each cost <= 1,000,000, budget is an integer 0 through 200,000,000,000. Do not mutate the inputs. Aim for expected O(n) time.

Examples:
- topics=[1,2,1,3], costs=[1,1,1,1], budget=10 -> 3
- topics=[1,2,3], costs=[2,3,4], budget=5 -> 2
- topics=[1,2,3], costs=[1,100,1], budget=2 -> 1
- topics=[1,2,3], costs=[0,0,0], budget=0 -> 3

Implement longestFeedSpan(topics,costs,budget).

Run node tests.js from this directory or python scripts/run_problem.py practice/2027-01-01-javascript/medium from the repository root. Record a genuine attempt before opening reference/.
