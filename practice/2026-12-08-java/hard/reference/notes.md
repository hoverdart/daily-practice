# Independent Backup Dispatch Route — solution notes

## Recognition signals
The backup must avoid the union of edges from all optimal paths, not merely the edges of one reconstructed path. Positive weights permit Dijkstra. Distances to a fixed destination suggest a reversed graph.

## Brute force versus optimal
Enumerate all simple paths, identify the cheapest ones, mark their edge union, and enumerate surviving simple paths. The number of paths can be exponential or factorial in n. Instead use three Dijkstra searches: from s on the original graph, from t on the reversed graph, and from s after disabling edges.

## Invariant and proof
Let ds[u] be the shortest original distance from s to u, dt[v] the shortest original distance from v to t, and D=ds[t]. A directed edge (u,v,w) belongs to some minimum path iff ds[u] and dt[v] are finite and ds[u]+w+dt[v]=D. Necessity: each prefix and suffix of an optimal path is shortest, or replacing one would improve the walk and hence the path. Sufficiency: concatenate a shortest prefix, the edge, and a shortest suffix. The resulting walk costs D; because all weights are positive, any repeated vertex would imply a removable positive-cost cycle, contradicting optimality. Hence this walk is a minimum path. The condition marks exactly the edge union, including tied parallel edges. The third search optimizes over precisely the allowed graph.

Each Dijkstra search maintains tentative distances; popping a nonstale minimum entry settles its distance by nonnegative relaxation. Stale entries are skipped. Preserve edge IDs when constructing adjacency lists; endpoint pairs alone cannot distinguish parallel edges.

## Complexity
Building both adjacency lists and marking edges costs O(n+m). Each lazy binary-heap search performs at most m successful relaxations and uses at most O(m+1) queue entries, so total O((n+m) log(n+m+1)) time and O(n+m) auxiliary space. Distances require long (a simple path can cost nearly 10^14). INF=Long.MAX_VALUE/4 leaves safe addition headroom; guard unreachable endpoints.

## Common mistakes
Deleting only one chosen shortest path, deleting all edges between the same vertices, using forward adjacency for dt, computing marks while changing the graph, ignoring stale heap entries, returning -1 for s=t, and using int for distances or subtraction-based comparators. Strict positivity is important to the simple-path membership proof; zero cycles would require extra care if simple paths rather than walks were required.

## CS61B connections
Directed adjacency lists, Dijkstra edge relaxation and priority queues, graph reversal, path reconstruction versus distance labels, asymptotic heap analysis. This revisits the October 5 shortest-path weakness and extends December 7's reverse-graph exercise without enumerating paths.
