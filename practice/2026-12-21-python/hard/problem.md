# Earliest Station Activation — Hard / optional stretch

A directed network contains n stations, numbered 0 through n-1. Each connection (u,v,w) takes w nonnegative seconds to transmit an activation signal. Several stations are scheduled to activate independently at given times; duplicate schedules are allowed. Once a station activates, it can immediately transmit along all outgoing connections in parallel. The earliest signal wins; no bandwidth constraints.

Return the earliest activation time of each station, or -1 if no signal can ever reach it. Do not mutate inputs.

Implement `activation_times(n: int, edges: list[tuple[int,int,int]], seeds: list[tuple[int,int]]) -> list[int]`.

Example: n=5, edges=[(0,1,4),(2,1,1),(1,3,2),(3,2,0)], seeds=[(0,0),(2,2)] -> [0,3,2,5,-1].
A seed may receive an earlier signal: n=2, edges=[(0,1,1)], seeds=[(0,0),(1,9)] -> [0,1].

Constraints: 0 <= n <= 100,000; at most 200,000 edges and 200,000 seeds; all vertices valid; 0 <= w,time <= 10^9; parallel edges, self-loops, and zero weights allowed. Aim for near-linearithmic time without running a search from each seed. No seeds means all -1.
