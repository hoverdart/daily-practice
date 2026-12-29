# Review — Escalation Routes with Credits — Hard / Optional

Read only after attempting.

## Recognition signals
Weighted edges, possible negative costs, and guaranteed acyclicity. Standard BFS ignores unequal weights; Dijkstra's settled-vertex argument fails with negative weights. A DAG provides an ordering in which every predecessor is processed first.

## Brute force vs optimal
Enumerating paths can be exponential, even in a DAG. Bellman–Ford relaxes all edges up to V-1 times, O(VE+V) with in-place relaxations; it tolerates negative edges but ignores acyclicity. Instead topologically sort using Kahn's algorithm and relax each outgoing edge exactly once, in that order.

## Invariant and proof
Indegree tracks edges from unprocessed vertices. A queued vertex has no unprocessed predecessors. When processing u, each possible last edge of a path ending at u has already been relaxed, so dist[u] is final (or unreachable). Relaxation extends a real source path; skipping unreachable vertices prevents inventing paths. Decrement indegree even for unreachable vertices, since the order concerns the entire graph. Acyclicity ensures every vertex is processed. This proves correctness by induction on the topological ordering.

Trace the example: after processing 0, d1=2,d2=7; 1 still has a predecessor, so 2 precedes it. Processing 2 changes d1 to -2. Processing 1 changes d3 to 2. Dijkstra would have settled 1 too soon.

## Complexity
O(V+E) time; O(V+E) auxiliary space for adjacency lists, indegrees, distances and queue. Path magnitude ≤ (V-1)×10^9, safely within long. Do not add to Long.MAX_VALUE. Parallel edges are individually counted and relaxed.

## Common mistakes
Assuming numeric team IDs are topological; using only the source to seed Kahn's queue; not decrementing indegrees of unreachable vertices; treating a negative edge as a negative cycle; using int for distances or recursion that overflows on deep chains.

## CS61B connections
Graph representations, queue ADT (ArrayDeque), DFS postorder vs Kahn topological order, edge relaxation, shortest-path invariants. Contrast with Dijkstra: both relax edges, but finalization is justified differently. With cycles and negative weights, revisit Bellman–Ford; with nonnegative cycles, use Dijkstra. The independent test oracle is layered Bellman–Ford.
