# Review — One Restricted Relay

## Recognition signals
Fewest hops means unit-weight shortest paths. The remaining restriction budget changes which transitions are feasible, so a vertex alone is not a sufficient state. Model state as (vertex, used) with used=0 or 1.

## Brute force vs optimal
Enumerate feasible simple state paths (exponential), or run repeated relaxation on the expanded graph (O(n(n+m)) time; the test oracle does that). Instead use BFS. State encoding 2*v+used gives a dense array of size 2n. From (v,used), an edge of flag r leads to (to,used+r) only if used+r<=1. Build outgoing adjacency via head and next edge-index arrays, so each state enumerates only its outgoing edges.

Invariant: queued states have their shortest feasible hop counts and each state is enqueued once. Unit edges mean FIFO processes nondecreasing distance. Every legal original walk corresponds to an expanded walk of equal length and conversely. The first dequeued state at target is therefore optimal regardless of used; if neither is reached return -1. In the example, (2,1) reached in one hop is unable to use the restricted edge to 3, while (2,0) reached in two can.

## Complexity
O(n+m) time and O(n+m) auxiliary space. There are 2n states and at most 2m transitions. Marking distance on enqueue bounds queue capacity by 2n; no circular buffer needed. Alternative: two ordinary-edge BFS runs (one on reversed edges from target) and minimize the unrestricted path and the sum through each restricted edge, also O(n+m). For nonnegative variable hop costs use Dijkstra over states instead.

## Common mistakes
Marking only vertex as visited, requiring exactly one restricted edge instead of at most one, ignoring parallel edges, using adjacency matrices, forgetting source==target, marking on dequeue and overflowing queue, or returning early without freeing arrays.

## CS61B connections
BFS shortest paths, adjacency lists vs matrices, array queues, visited/dist arrays, state-space graphs. Explain why a path with more hops to an intermediate vertex may be more useful.
