# Review — Earliest Station Activation

Recognition: directed weighted graph, nonnegative weights, minimum arrival time, many sources. Think of a virtual source with an edge of weight t to every seed (u,t). Distances from that source are exactly the requested earliest times. BFS works only for equal edge weights with appropriate initial distances; negative weights would invalidate Dijkstra's settled-distance proof.

Brute force: run Dijkstra from each distinct seed and add the seed time, taking the minimum per station. This repeats most graph work. An alternative independent baseline is Bellman-Ford on the virtual-source graph, O(V(V+E+S)) time. Instead simulate the virtual source by initializing each seed's minimum scheduled time, then heapify all finite initial distances.

Invariant: each finite distance is a feasible arrival time; the smallest nonstale heap entry is final because any undiscovered better route would have to cross a frontier with no greater distance, contradicting the heap minimum (all edge weights nonnegative). Relax outgoing edges only when candidate is strictly smaller. Every finalized distance equals the true earliest arrival; unreachable vertices remain infinity. Seeds are not marked visited at initialization because another seed may activate them sooner. Parallel edges and zero cycles work with strict improvement.

Example: seeds 0 at 0 and 2 at 2. Popping 0 proposes station 1 at 4; popping 2 improves it to 3. Pop 1 at 3, propose station 3 at 5; old entry (4,1) is stale. Station 4 stays unreachable.

Complexity: build adjacency and initialize in O(V+E+S), S seed records. Heap entries at most V+E; with lazy duplicates, O(V+E+S+(V+E) log(2+V+E)) time and O(V+E) auxiliary space. An indexed heap gives O(S+(V+E) log(2+V)) time; Python heapq avoids decrease-key by pushing updates. This is the standard efficient near-linearithmic solution (not a claim of a universal tight lower bound). Input reading alone costs O(V+E+S) when returning all distances.

Common mistakes: mark seeds visited before pop, overwrite rather than min duplicate seed times, use BFS despite varying costs, reverse directed edges incorrectly, forget stale check, use -1 for internal infinity, return infinity instead of -1, push on equal candidate (zero cycles), confuse heap tuple order. Python uses heapq.heappush(heap,(time,vertex)) and heapq.heappop(heap).

CS61B: adjacency lists, priority queues, edge relaxation, Dijkstra's cut invariant and shortest-path trees. Re-read the existing graph review if stuck, but attempt first.
