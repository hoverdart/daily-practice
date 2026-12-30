# Review — Least Congested Relay

## Recognition
Weighted directed graph, single source, but minimize the maximum edge instead of the sum. Ask whether extending a route can ever improve its cost. max(cost,w) >= cost, and max is monotone in cost. This is a label-setting problem.

## Brute force to optimal
Enumerating simple paths is exponential. A more meaningful baseline sorts distinct edge thresholds and runs reachability for each threshold: first threshold making a vertex reachable is its answer. O(m log m + (m+1)(n+m)) worst-case time, O(n+m) space. For one target, binary search over thresholds plus BFS is defensible; repeating per vertex is expensive.

Use a min-heap of (best congestion,vertex), initialize source to 0, and relax with candidate=max(best[u],w). If candidate is smaller, update and enqueue. Ignore stale entries.

## Correctness
Each finite label corresponds to an actual route, hence is an upper bound on optimum. Suppose the first vertex u extracted with current minimum label c has an optimal route of smaller congestion. On that route, take the first vertex not yet finalized. Its predecessor was finalized with optimal cost; relaxing their edge must have installed a label no larger than that route's congestion, which is smaller than c. This contradicts extracting u as the minimum. Thus every current extraction finalizes the optimum; unreachable vertices retain infinity. Zero-cost cycles cannot cause repeated equal-cost updates because improvement is strict. Parallel edges are processed separately.

Trace example: direct 0->1 costs 6, but 0->2->1 gives max(4,4)=4. Adding edge 1->3 of weight 2 leaves cost 4. Adding weights would solve the wrong problem.

## Complexity
Adjacency construction O(n+m). Each finalized vertex's outgoing edges are scanned once. At most m successful relaxations, hence O(n+m log(m+1)) time (within the requested bound), O(n+m) space including stale heap entries. The empty route convention is valid for nonnegative weights.

## Common mistakes
- Summing instead of taking max.
- Marking vertices permanently visited on insertion, not extraction.
- Using a max-heap by default in C++; use greater<Entry>.
- Treating the directed graph as undirected; MST shortcuts do not generally solve this directed problem.
- Stopping on equal labels, or confusing unreachable -1 with a legal zero-cost path.

## CS61B connections
Priority queues, edge relaxation, Dijkstra's proof, adjacency lists, BFS reachability and comparison of path objectives. Compare with BFS (unit additive costs), ordinary Dijkstra (nonnegative additive costs), and DAG shortest paths (topological relaxation). Reimplement using threshold BFS for one target to understand the difference.
