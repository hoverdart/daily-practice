# Shortest Introduction Routes
Hard/stretch (optional) · JavaScript · 30–45 minutes

A directed network has n users numbered 0 through n-1. Each directed edge represents a one-step introduction. For every user, report [distance, numberOfShortestRoutes], where distance is the fewest edges from source and the count is modulo 1,000,000,007. An unreachable user has [-1,0]; the source has [0,1] (one empty route). Routes are distinct if their vertex sequences differ. Each ordered edge occurs at most once; loops and cycles are allowed. 1 <= n <= 100,000, 0 <= edges.length <= 300,000, source is valid. Aim for O(n+edges.length) time and space. Do not mutate input.

Example: n=4, edges=[[0,1],[0,2],[1,3],[2,3]], source=0 -> [[0,1],[1,1],[1,1],[2,2]].

Implement shortestRouteCounts(n,edges,source).

Run node tests.js from this directory or python scripts/run_problem.py practice/2027-01-01-javascript/hard from the repository root. Record a genuine attempt before opening reference/.
