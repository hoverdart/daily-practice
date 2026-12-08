# Independent Backup Dispatch Route

**Difficulty:** hard · Java

A directed network has n vertices numbered 0..n-1. Each edge row is [from,to,weight]; weights are strictly positive and parallel edges are allowed. Before choosing a backup route from s to t, disable every individual edge that appears on **at least one** minimum-cost s-to-t path in the original network. Return the minimum cost of a route using only surviving edges, or -1 if no route remains. If s=t, return 0 (the empty path). Do not mutate the edges.

- 1 <= n <= 100,000; 0 <= edges.length <= 200,000.
- 1 <= weight <= 1,000,000,000; valid vertex indices.
- Aim for O((n+m) log(n+m+1)) time, where m is the number of edges. Return long.

Examples:
- n=4, edges=[[0,1,2],[1,3,2],[0,2,2],[2,3,2],[0,3,7]], s=0,t=3 → 7. Both cost-4 paths lose all their edges.
- n=3, edges=[[0,1,1],[0,1,4],[1,2,1],[0,2,9]], s=0,t=2 → 9. The expensive parallel edge survives, but cannot reach 2 through the disabled edge.
- n=2, edges=[[0,1,1],[0,1,5]], s=0,t=1 → 5.
- n=2, edges=[[0,1,1]], s=0,t=1 → -1.

## API

```java
public static long backupCost(int n, int[][] edges, int s, int t)
```

Run from this directory: `javac Solution.java TestSolution.java && java TestSolution`. Tests target your starter; they are expected to fail until implemented. To check the reference without changing your starter, run `python scripts/check_reference.py practice/2026-12-08-java` from the repository root.
