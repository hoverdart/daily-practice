# Cheapest Dispatch Alternatives — Review

Recognition: directed graph, additive positive weights, minimum cost plus number of optimal choices. BFS only works for equal weights. Exhaustively enumerate simple paths (exponential); positivity ensures shortest walks are simple. Another valid approach: compute distances, keep only tight edges dist[u]+w=dist[v], then count paths in increasing-distance order.

Combine counting with Dijkstra. dist[v] is the best distance discovered; ways[v] counts discovered routes attaining it modulo M. Initialize source (0,1), others infinity/0. On strict improvement replace both labels and push a new heap entry. On equality add counts, no new heap entry. Ignore stale entries.

Why this works: the standard Dijkstra settled-distance invariant holds. Every predecessor of a shortest path to v has strictly smaller distance, because w>0. Its count is finalized before v is popped. Every optimal route has one final edge, and summing counts over tight incoming edges counts each route exactly once. Parallel edges correspond to different final links, so each contributes separately. Early return on popping t is safe under positivity. With zero-weight edges, equal-distance predecessors may be processed later, and zero cycles complicate the very meaning of counting walks; this algorithm is not justified for that case.

Complexity: adjacency O(n+m); at most m successful relaxations, O(m+1) heap entries; time O(n+m+(m+1) log(m+2)), commonly O((n+m) log(n+m+1)); auxiliary space O(n+m). Positive shortest paths use at most n-1 edges, so 64-bit distances suffice. With counts each below M, their sum <= 2M-2 fits a signed 32-bit int.

Mistakes: adding on improvement instead of replacing; pushing on equality and propagating counts twice; using default max heap; ignoring stale entries; deduplicating parallel edges; using int for distance. Return unreachable based on distance, not ways==0 (modulo may yield zero).

CS61B: adjacency lists, priority queues, shortest-path trees vs. shortest-path DAGs, edge relaxation, graph traversal, topological dynamic programming. C++: priority_queue<Entry,vector<Entry>,greater<Entry>> is a lexicographic min-heap for pairs; top then pop, not pop returning an element.
