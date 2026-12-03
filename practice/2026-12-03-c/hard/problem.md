# Cheapest Expedition with Limited Transfers — Hard / Stretch

A directed relay network charges a signed cost for each transfer: some links award rebates. Find the cheapest walk from s to t using at most H edges. A walk may revisit vertices and edges; the empty walk is permitted when s==t. Negative cycles are allowed, but the hop limit makes the optimum finite. Return whether a qualifying walk exists and write its cost if so.

## API
```c
typedef struct { int from,to,cost; } Edge;
int cheapest_bounded(int n,const Edge *edges,int m,int s,int t,int H,long long *out);
```
- 1 <= n <= 2000, 0 <= m <= 10000, 0 <= H <= 100.
- Vertex IDs are 0..n-1. -10^9 <= cost <= 10^9.
- Self-loops and parallel edges allowed. edges may be NULL if m=0; out is non-NULL.
- Return 1 and set *out to minimum cost if reachable; return 0 and leave *out unchanged if unreachable; return -1 and leave *out unchanged on allocation failure.
- Do not mutate input. Aim for O(n + H(n+m)) time and O(n) extra space.

## Examples
- n=3, edges=(0,1,4),(1,2,-10),(0,2,1), s=0,t=2: H=1 -> 1, H=2 -> -6.
- n=2, edges=(0,0,-3),(0,1,5), s=0,t=1,H=3 -> -1.
- n=2, no edges, s=0,t=1,H=10 -> unreachable.
- n=1, edge=(0,0,-4), s=t=0,H=2 -> -8 (not 0).

## Interview prompt
Why would Dijkstra be inappropriate? What information must be preserved across rounds to prevent a single round from taking several edges?

