# Reasoning — Cheapest Expedition with Limited Transfers

## Recognition
A directed weighted graph, signed costs and an explicit edge budget suggest bounded Bellman–Ford or layered DAG dynamic programming. Dijkstra's finalization requires nonnegative costs; BFS minimizes hops rather than total cost. A negative cycle can improve a walk only as often as the hop budget allows.

## Baseline
Enumerate all walks of up to H edges, updating the best every time t is reached. With maximum outdegree D, up to O(1+D+...+D^H) states, and O(H) recursion depth (plus adjacency storage). Fine for a tiny independent oracle, not production. Another option stores the full (H+1) by n DP table; valid but unnecessary if only the cost is requested.

## Optimal layered relaxation
Let prev[v] be the minimum cost to v using at most h edges (INF if unreachable). Initialize h=0 with prev[s]=0 and other entries INF. For the next round:
1. Copy prev into next to permit walks shorter than h+1.
2. For each edge u->v of cost w, if prev[u] is finite, update next[v]=min(next[v],prev[u]+w).
3. Swap arrays.

Proof by induction: any walk of at most h+1 edges either has at most h edges, represented by the copy, or ends with an edge whose prefix has at most h edges, represented by a relaxation. Every candidate is itself feasible. Thus next has exactly the desired optimum. Reading only prev ensures no edge consumes a value produced in the same round. If next==prev, the deterministic recurrence has reached a fixed point and later rounds cannot improve it. Do not stop merely because t became reachable.

Example edges 0->1 cost 4, 1->2 cost -10, 0->2 cost 1:
h=0: [0,INF,INF]; h=1: [0,4,1]; h=2: [0,4,-6].
An in-place update in the order 0->1 then 1->2 would incorrectly report -6 after only one round.

Alternative view: expand vertex v into (v,h); edges go only from layer h to h+1. This is a DAG even if the original contains cycles. Topological relaxation permits negative edges; the rolling table compresses the layers.

## Complexity
O(n + H(n+m)) time, O(n) auxiliary space (input edge list excluded). At most 100 edges of magnitude 10^9 means every feasible cost has magnitude <=10^11; use long long and never add to INF. Returning reachability separately avoids confusing a legitimate cost of -1 with failure. The bound is the standard worst-case layered-DP target under these constraints, not a claim of a general lower bound.

## Common mistakes
- Use a single in-place array and accidentally traverse multiple edges per round.
- Return 0 immediately for s==t, overlooking profitable bounded cycles.
- Discard negative cycles as unbounded; the hop limit changes the problem.
- Use Dijkstra with negative weights, or return when t is first reached.
- Forget to carry old labels forward for an at-most constraint.
- Add to INF, use int distances, or forget to free both buffers after swapping.

## CS61B connections
Shortest-path edge relaxation, graph edge-list representation, topological ordering and algorithm preconditions. Compare with Dijkstra's priority queue: its ordering makes labels final when edge costs are nonnegative, whereas layered DP uses a known acyclic dependency order. This is also a space-optimization example: only the previous layer is needed.

