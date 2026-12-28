# Review — Return Depots Before Closing

## Recognition signals
Single source, earliest arrival, directed nonnegative weighted roads, vertex deadlines. BFS only works for equal weights. Earliest arrival dominates every later arrival at the same vertex: following the same suffix earlier can only help with upper time bounds. No extra state is needed.

## Brute force vs efficient approach
Enumerating paths can be exponential. A layered Bellman-Ford-style DP over at most n-1 edges is O(nm+n^2) for the copying oracle (O(n) space). A feasible walk can have a nonnegative cycle removed without making later arrivals later, so simple paths suffice. Dijkstra with a deadline check in each relaxation is faster.

Build adjacency lists. Initialize source only if open. Pop the smallest tentative time from a min-heap; skip stale entries; for each outgoing edge compute t+w and accept only if strictly before the destination deadline and strictly better than the current distance. Heap entries (time, vertex) order by time then vertex.

Invariant: finite tentative labels are feasible arrivals; when a nonstale minimum is removed it is optimal. Suppose a better feasible path existed to u. The first not-yet-finalized vertex on it has a finalized predecessor; that predecessor's earliest time is no later than its arrival on the hypothesized path, so its outgoing relaxation is feasible and puts a label no larger than that prefix time in the heap. Nonnegative weights make that prefix no larger than the better arrival at u, contradicting the minimum. Zero edges do not break the argument.

Time O(n+m log(m+1)) with lazy duplicate heap entries (plus linear adjacency setup); with an indexed heap O((n+m) log(n+1)). Space O(n+m). Parallel edges can make m larger than n squared, so don't casually bound lazy heap size by n. Output conversion is O(n).

## Common mistakes
Using <= closing rather than <; checking only final destinations; marking visited at discovery; forgetting to skip stale heap entries; adding undirected edges; updating on equality (zero cycles can cause endless reinsertions); assuming a closed source is reachable. Keep Python heapq names and tuple ordering straight.

## CS61B connection
Adjacency lists, priority queue abstraction, binary heap swim/sink, relaxation and settled vertex invariants. If roads instead opened at certain times, or a route's permitted next moves depended on history, prove dominance again before reusing one label per vertex.
