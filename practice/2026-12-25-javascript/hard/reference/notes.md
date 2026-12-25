# Reference notes — Alternating Dispatch Channels

Read only after your own attempt.

## Recognition
The validity of the next edge depends on the last edge, so a vertex alone is not a sufficient search state. All allowed transitions cost one hop.

## Brute force versus optimal
Enumerating alternating walks can loop forever on cycles, and limiting to simple paths in the original graph can miss valid routes. A shortest path in the expanded graph is simple in its state vertices, but enumerating those paths remains exponential. Construct adjacency lists and run BFS over (hub,last channel), with two virtual start states of distance zero at source, one for each channel. From (u,last), only follow edges with channel != last; transition to (v,channel). The two start states represent permission to choose either first edge, not real prior edges. Take the smaller reachable distance for each hub.

## Invariant and correctness
The queue is in nondecreasing distance order. The first discovery of each expanded state gives its shortest valid distance since transitions are unit-cost. Paths in the expanded graph correspond to alternating walks in the original graph, except for the virtual start. Minimizing across a hub's two states yields its true minimum. The last example demonstrates why visiting a hub once is insufficient.

## Complexity
There are 2n states; scanning a hub's list for each last-channel state costs at most twice its degree. O(n+E) time, O(n+E) space including adjacency and output. A typed array queue of capacity 2n suffices because each state is discovered once. With unequal nonnegative weights, replace BFS with Dijkstra on the same state graph and handle stale heap entries.

## Common mistakes
Use a single visited flag per hub; seed only one channel; mark on pop and enqueue duplicates; use Array.shift repeatedly; ignore parallel edges and self-loops; take min(-1,positive) without handling unreachable states. Distances fit Int32 under the bounds.

## CS61B
Adjacency lists, BFS, edgeTo/path-state reasoning, FIFO queues, shortest paths, and Dijkstra's distinction from BFS. This deliberately returns to unweighted graph fundamentals before more weighted variants.
