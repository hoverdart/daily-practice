# Fastest Courier, Fewest Handoffs

A directed network contains n stations numbered 0 through n-1. Each edge [u,v,w] is a transfer from u to v taking w minutes. A courier wants to get from source to target in minimum total minutes. Among all walks with minimum total minutes, choose one with the fewest edges. Return a long array [minutes, numberOfEdges], or [-1,-1] if unreachable. The empty walk from a station to itself is valid. Parallel edges, self-loops and zero-minute edges are permitted. Do not modify edges.

Example: n=4, edges=[[0,1,2],[1,3,3],[0,3,5],[0,2,1],[2,3,5]], source=0,target=3 -> [5,1]. The two-edge route also takes 5, but has more handoffs.

Constraints: 1 <= n <= 100,000; 0 <= edges.length <= 200,000; 0 <= w <= 1,000,000,000; source/target and edge endpoints are valid. Aim for a heap-based near-linear graph algorithm, not enumeration of paths.

## Interface

```java
public static long[] bestRoute(int n, int[][] edges, int source, int target)
```

Implement in Solution.java. Run from repo root: `python scripts/run_problem.py practice/2026-12-22-java/hard`. Do not open reference/ until you have made a genuine attempt.
