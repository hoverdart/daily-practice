# Solution notes

## Recognition signals
Directed graph, nonnegative additive costs, a requirement to use exactly one special edge. Nonnegative weights imply Dijkstra rather than BFS or Bellman–Ford. Exactly one special traversal supplies a natural split point. Repeated queries for costs to a single target suggest a reverse graph.

## Brute force to efficient approach
Enumerating all walks is not viable (cycles yield infinitely many walks). Even running Dijkstra separately for each of k marked edges would repeat work, costing O(k(n+m log(m+2))). Instead remove all marked edges from the graph for the shortest-path computations. For any fixed marked edge i=(u,v,w), a qualifying walk has an ordinary prefix s→u, then that edge, then an ordinary suffix v→t.

Compute A[u]=ordinary distance from s to u via forward Dijkstra. Compute B[v]=ordinary distance from v to t via Dijkstra from t on the reversed ordinary graph. Reversing every edge reverses every walk with the same cost; it does not make the original graph undirected.

Scan each marked edge, skipping unreachable endpoints. Its best possible total is A[u]+w+B[v]. Python tuple comparison on (cost,index) implements the required tie-breaking. If there are no candidates, return None.

## Example
For ordinary edges 0→1 cost 1, 2→3 cost 1, and 0→3 cost 0, plus marked 1→2 cost 0 (index 1), A[1]=1 and B[2]=1. The candidate costs 2. The ordinary direct route of cost zero is deliberately excluded because it contains no inspection.

## Correctness
Dijkstra invariant: every non-stale minimum heap pop settles a true shortest distance because all edge weights are nonnegative. Strict improvements create new heap entries; older entries whose distances differ from dist[u] are stale. Zero-weight edges do not violate this argument. The reverse graph gives correct ordinary suffix distances.

For any feasible walk with unique marked edge i, its prefix and suffix consist only of ordinary edges, so their costs are at least A[u] and B[v]. Thus that walk costs at least the candidate for i. Conversely, if both distances are finite, concatenate their shortest ordinary walks with i to realize exactly that candidate; revisiting vertices is allowed. This establishes equality for every feasible marked edge. Taking the lexicographic minimum across them yields the globally required result, including index ties. The argument also handles s=t and marked self-loops without any special early exit.

## Complexity
Let m be all edges and m0 ordinary edges. Each Dijkstra initializes O(n) distances, scans at most m0 edges, and performs at most m0+1 pushes with the lazy heap. Total time O(n+m+(m0+1)log(m0+2)), commonly written O(n+m log(m+2)); auxiliary space O(n+m) for the two adjacency lists, distances and heap. This is the standard efficient two-search solution. Input scanning alone costs Omega(m). An indexed heap can reduce the logarithm to log n; Python heapq uses lazy duplicates.

## Common mistakes
- Leaving marked edges in either Dijkstra: the chosen walk could traverse multiple marked edges.
- Running the second search forward from t in a directed graph.
- Returning the unrestricted shortest path, or returning zero immediately when s=t.
- Treating parallel marked edges as identical or comparing only cost without index.
- Using BFS with unequal weights, or prematurely marking a vertex when pushed.
- Forgetting to import heapq functions, mixing up (distance,vertex) order, or using a max heap.
- Adding infinite distances to candidates; check both endpoints first.

## CS61B connection
Adjacency lists, directed graph reversal, shortest-path relaxation, priority queues, lazy versus indexed binary heaps, and graph reduction. An alternative is a two-layer graph with states (vertex, inspectionUsed), with ordinary edges within each layer and marked edges crossing from unused to used. Dijkstra on this expanded graph with lexicographic labels also works; the split solution avoids explicitly storing layers and highlights the reusable reverse-search pattern. The test oracle uses layered Bellman–Ford rather than the split formula.

## Python recall
`from heapq import heappush, heappop`; a list containing (0,start) is already a heap. Relax only if nd < dist[v], then heappush(heap,(nd,v)). On pop, skip if d != dist[u]. Python integers preserve exact finite path costs even beyond 32-bit range.
