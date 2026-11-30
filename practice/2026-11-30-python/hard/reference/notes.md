# Earliest Delivery on a Scheduled Network — Explanation

## Recognition
Earliest arrival, directed graph, positive travel times, periodic availability, unlimited waiting. Ordinary BFS ignores unequal elapsed costs; static-weight Dijkstra ignores departure-dependent waiting. A FIFO time-dependent shortest-path problem can still use Dijkstra with a modified relaxation.

## Brute force
Expand each vertex into (vertex,time) states, adding unit wait edges and scheduled travel transitions. Process reachable states by increasing time. If target is reachable in the static graph, a simple path of at most V-1 edges can be followed with at most max(period-1+travel) elapsed per edge. Thus horizon H=(V-1)*max(period-1+travel) suffices, but time and memory O(H(V+E)) and O(HV) for a direct time-table scan are prohibitive. The test oracle uses this independent method only on small graphs.

## Optimal relaxation
At time t, waiting = (phase-t) % period (Python modulo with positive divisor is nonnegative). Next departure is t+waiting; arrival is t+waiting+travel. Store earliest known absolute arrival dist[u]; initialize dist[source]=start. Pop the minimum (time, vertex) from heapq; skip stale entries, relax outgoing edges using the formula, and push strict improvements. Return when target is popped non-stale, or -1 when heap empties.

## FIFO invariant and proof
The earliest scheduled departure at or after t is nondecreasing in t, so each edge's earliest-arrival function is nondecreasing. An earlier arrival at a vertex can wait to reproduce any later arrival's onward journey, so only one label per vertex is necessary. Suppose a popped non-stale vertex had a better route. On that route, take the first not-yet-settled vertex; its predecessor was settled at an arrival no later than that route's arrival. FIFO relaxation would have given that frontier vertex a label no later than the hypothetical better route to the popped vertex (travel is positive). That contradicts extraction of the minimum label. Hence popped labels are final, including the target.

Example: period=5, phase=2, t=3: (2-3)%5=4, departure 7, arrival 10 if travel=3.

## Complexity
Build adjacency O(V+E); each settled vertex scans its outgoing edges once. At most E+1 heap pushes, each O(log(E+2)). Total O(V+E log(E+2)) time, O(V+E) space for adjacency, distances and lazy heap entries. This is the efficient standard label-setting approach, not a claim of a universal comparison lower bound. It is independent of the numeric time horizon.

## Mistakes
Returning on discovery instead of heap pop; treating phase as a delay; forcing a full period when already aligned; using elapsed instead of absolute time; ignoring stale heap entries; assuming all time-dependent graphs are FIFO. If waiting were forbidden, one label per node might fail. In Python use import heapq, heapq.heappush and heapq.heappop; never use list.pop(0) as a priority queue.

## CS61B connection
Adjacency lists, priority queues, binary heaps, edge relaxation, shortest-path invariants, and lazy decrease-key. Contrast with BFS, Bellman–Ford and DAG relaxation from the existing graph review.
