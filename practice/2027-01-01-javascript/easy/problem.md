# Mutual Follow Pairs
Easy · JavaScript · 15–20 minutes

An event replay contains directed follow records [u,v] meaning user u follows user v. Some records repeat. Count unordered pairs of distinct users who follow each other. Ignore self-follows; a reciprocal pair counts once regardless of repeated records. IDs are integers 0 through 1,000,000,000; 0 <= edges.length <= 200,000. No mutation of input. Aim for expected linear time.

Examples:
- [[1,2],[2,1],[1,2],[2,3]] -> 1
- [[1,1],[2,3]] -> 0
- [[0,1],[1,0],[1,2],[2,1]] -> 2

Implement mutualPairs(edges) in solution.js.

Run node tests.js from this directory or python scripts/run_problem.py practice/2027-01-01-javascript/easy from the repository root. Record a genuine attempt before opening reference/.
