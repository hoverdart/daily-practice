# Fastest Courier, Fewest Handoffs: reference notes

Read only after attempting.

## Recognition
Weighted directed graph, nonnegative weights, minimum sum, then a tie-break on another additive metric. BFS only minimizes edge count. A single scalar distance loses information on equal-time routes.

## Brute force vs optimal
Enumerating simple paths is exponential. Layered Bellman-Ford over at most n-1 edges is O(n(n+m)) time and is useful as a small-test oracle. Use Dijkstra with lexicographic labels (time,hops). Each edge adds (w,1). Lexicographic order is preserved by adding the same pair, and every edge increases the pair strictly, even if w=0.

## Invariant and proof
dist[v],hops[v] is the best pair discovered so far. A non-stale minimum heap label is final: if a better path existed, its first not-yet-final vertex would have a prefix label no greater than that better path, and relaxation from its finalized predecessor would have put that prefix into the queue before this extraction. Contradiction. Therefore the first non-stale target extraction is optimal. Removing any cycle never worsens time and strictly reduces hops, so an optimal walk can be simple. This also justifies n-1 rounds in the oracle.

## Complexity
Adjacency list construction O(n+m), each edge is relaxed at most once from a finalized vertex, and O(m+1) heap insertions/deletions. Lazy-heap time O(n+m+(m+1) log(m+2)); auxiliary space O(n+m). For simple graphs log m = O(log n); do not silently assume this for arbitrary parallel edges. Use long: a simple path can cost nearly 10^14.

## Common mistakes
Ordering the heap only by time, rejecting equal-time improvements with fewer edges, checking stale time but not hops, marking visited on insertion, using int for distance, subtracting in comparators, assuming no zero-weight cycles, or traversing reverse edges that do not exist. PriorityQueue orders its head by its comparator; iteration is not sorted. Java API: https://docs.oracle.com/en/java/javase/24/docs/api/java.base/java/util/PriorityQueue.html

## CS61B connections
Adjacency lists, edge relaxation, min-priority queues and heap costs, Dijkstra correctness, comparison ordering. First implement ordinary distance-only Dijkstra on paper; then identify the exact changes needed for tie-breaking. This is a stretch, not required homework.
