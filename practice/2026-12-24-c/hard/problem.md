# Minimum Relay Reconfigurations — Hard / optional stretch

A directed network of relays can transmit along links. Some links use the current configuration (cost 0); others require one reconfiguration (cost 1). The cost of a route is the sum of link costs, regardless of the number of hops. Find the minimum reconfigurations from s to t.

```c
typedef struct {int from,to,cost;} Link;
int min_reconfigs(int n,const Link *edges,int m,int s,int t);
```

- 1 <= n <= 100000, 0 <= m <= 200000, vertices 0..n-1.
- Every link has cost 0 or 1. Self-loops, cycles and parallel links are allowed.
- edges may be NULL if m=0. Inputs are read-only; s,t are valid.
- Return -1 if unreachable, -2 on allocation failure. If s=t return 0.
- Target O(n+m) time and space. First solve correctly; optimize if time permits.

Example: links (0,1,1), (0,2,0), (2,1,0), (1,3,1), s=0,t=3 -> 1.
A path with more hops can have lower cost. Explain why a visited flag set at discovery can be incorrect.
