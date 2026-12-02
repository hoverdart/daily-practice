# Reasoning — Fastest Alternating-Channel Dispatch

## Recognition signals
Weighted directed network, nonnegative costs, additive travel time, plus a restriction depending on the last action. Ordinary Dijkstra on station alone is insufficient because two arrivals at one station may enable different outgoing links. The correct vertex is a state, not merely a physical station.

## Brute force → optimal
Enumerating walks can fail to terminate because cycles are allowed. Instead use states (u,last) for last channel in {0,1,2,NONE}. There are at most 4n states; NONE is reachable only initially. From (u,last), a link u→v of channel c is legal if c differs from last. Transition to (v,c) at cost travel + penalty[last][c], or just travel if last is NONE. One baseline is synchronous Bellman–Ford on the expanded graph, O(V' E') time and O(V'+E') space, where V' ≤ 4n and E' ≤ 3m (two ordinary previous channels and NONE per link). No negative edge exists, so use Dijkstra instead, generating neighbors from the original adjacency list.

## Relaxation and correctness
dist[u][last] is the smallest cost discovered to reach that full state. Initialize only dist[source][NONE] to zero. The min-heap stores (distance, station, last); discard entries whose distance no longer equals dist. For each legal edge, relax the destination channel state using its transition cost. Nonnegative transition weights give the standard Dijkstra label-setting invariant: a current minimum non-stale pop cannot be improved by an undiscovered cheaper route. Every original valid walk corresponds to a path in the expanded graph and vice versa, with identical cost. Therefore the first non-stale pop of any target-channel state is the globally cheapest valid walk. If the queue empties, no target state is reachable.

Example: a channel-0 arrival at station 1 costing 1 is not a substitute for a channel-1 arrival costing 4 if the next link requires channel 0. Keep both distances. A self-loop with a different channel can be useful, so never prohibit revisiting a physical vertex. Strict relaxation handles zero-cost cycles without repeatedly inserting equal distances.

## Complexity
With V'=4n and E'≤3m, adjacency construction is O(n+m). Lazy heap Dijkstra takes O(n+m+(m+1) log(m+2)) time, often written O((n+m) log(n+m+1)); O(n+m) space including heap duplicates and adjacency. With an indexed decrease-key heap the conventional bound is O((n+m) log(n+1)). For parallel edges the lazy heap can grow with m, not just n. A simple path in the expanded graph uses at most 4n-1 edges; each costs at most 2×10^9, so long long is sufficient.

## Common mistakes
- Using dist[u] or visited[u] instead of dist[u][last].
- Treating the first edge as a real previous channel or indexing penalty[3].
- Forgetting direction, or assuming penalties are symmetric.
- Marking states final when inserted instead of when popped; missing stale entries.
- Using default priority_queue (max-heap) rather than greater<tuple<...>>.
- Adding two ints before promotion, or using INT_MAX for distances.
- Returning on target discovery rather than its non-stale pop.

## CS61B connections
Adjacency lists, edge relaxation, shortest-path trees, priority queues/binary heaps, and BFS vs Dijkstra assumptions. State-space expansion is the same modeling skill used in grid searches with direction, remaining resources or parity. If every expanded transition had equal weight, BFS would suffice; if weights were only 0/1, a deque could replace the heap.
