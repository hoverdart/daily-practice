# Return Depots Before Closing — Hard / optional stretch

A courier begins at depot source at time 0 and can travel along directed roads. Each road (u,v,w) takes w nonnegative time units. Depot v can be entered only at times strictly less than closing[v]. This rule applies to the starting depot as well; if it is closed at time 0, no route is possible. A courier may depart immediately after arriving at an open depot. Roads themselves never close; there is no benefit from waiting. Passing through a closed depot is forbidden, even if the final destination is open.

Implement `return_times(n, edges, closing, source)` to return the earliest feasible arrival at every depot, or -1 for unreachable depots. Do not mutate inputs. Self-loops, zero-time roads, parallel roads and disconnected components are allowed.

Example: n=4, edges=[(0,1,7),(0,2,2),(2,1,1),(1,3,2)], closing=[1,9,9,6], source=0 -> [0,3,2,5]. An arrival at the closing time itself is invalid.

Constraints: 1 <= n <= 100,000, 0 <= len(edges) <= 200,000, 0 <= w <= 10^9, 0 <= closing[v] <= 10^15; vertices are integers in [0,n). Aim for near-linearithmic time.

Run `python tests.py`. Record your attempt before opening reference/.
