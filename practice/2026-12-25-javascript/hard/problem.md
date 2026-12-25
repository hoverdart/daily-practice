# Alternating Dispatch Channels

A directed dispatch network contains n hubs numbered 0 through n-1. Every edge has a channel type 0 or 1. A message can start on either channel but consecutive edges on its route must use different channels. For every hub, return the minimum number of edges needed to reach it from source using a valid route, or -1 if unreachable. The source has distance 0.

Implement `alternatingDispatch(n, edges, source)`. Each edge is [from,to,channel]. Parallel edges, self-loops, cycles, and revisiting hubs are allowed. 1 <= n <= 100,000; 0 <= edges.length <= 200,000; valid endpoints and channels. Do not mutate input. Aim for O(n+edges.length) time and space.

Examples:
- n=3, edges=[[0,1,0],[1,2,0]], source=0 -> [0,1,-1]
- n=3, edges=[[0,1,0],[1,2,1]], source=0 -> [0,1,2]
- n=4, edges=[[0,1,0],[0,2,0],[2,1,1],[1,3,0]], source=0 -> [0,1,1,3]

Optional stretch: explain how the algorithm would change if edges had nonnegative unequal travel costs. Run: `node tests.js`.

Make a genuine attempt before opening reference/.
