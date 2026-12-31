# One Restricted Relay
Hard / optional stretch · C11 · 30–45 minutes

A directed network contains ordinary and restricted edges. Each edge costs one hop. Find the fewest hops from source to target using at most one restricted edge traversal total, or return -1 if impossible. The empty route from a vertex to itself costs zero.

Implement:
```c
typedef struct { int from, to, restricted; } Edge;
int shortest_route(int n, const Edge *edges, int m, int source, int target);
```

Example: 0->2 restricted, 0->1 ordinary, 1->2 ordinary, 2->3 restricted. From 0 to 3, the two-hop route is invalid, but 0->1->2->3 is valid (3 hops).
Two restricted edges in series without alternatives -> -1.

Constraints: 1 <= n <= 100,000, 0 <= m <= 300,000; endpoints, source and target in [0,n); restricted is 0 or 1. Parallel edges, loops and cycles allowed. edges may be NULL for m=0. Input is read-only, memory available. Aim for O(n+m) time.

Run `cc -std=c11 -O2 -Wall -Wextra tests.c -o /tmp/run_hard && /tmp/run_hard` from this directory.
