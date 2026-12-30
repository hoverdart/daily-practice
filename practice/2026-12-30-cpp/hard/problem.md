# Least Congested Relay
Hard / optional · C++17 · 30–45 min

A directed communication network has n relays numbered 0 through n-1. Each edge (u,v,w) has nonnegative congestion w. The congestion of a route is the maximum edge congestion along it, not the sum. For a given source s, return the minimum possible route congestion to every relay; return -1 for an unreachable relay. The empty route to s has congestion 0. Parallel edges, self-loops and cycles are allowed.

Implement:
```cpp
std::vector<long long> leastCongestion(int n,
    const std::vector<std::array<int,3>>& edges, int s);
```

Examples:
- n=4, edges=[[0,1,6],[0,2,4],[2,1,4],[1,3,2],[2,3,9]], s=0 -> [0,4,4,4].
- n=3, edges=[[1,2,0]], s=1 -> [-1,0,0].

Constraints: 1 <= n <= 100,000, 0 <= m <= 200,000; 0 <= w <= 1,000,000,000; valid endpoints. Do not mutate inputs. Aim for O((n+m) log(n+m+1)) time or better, O(n+m) space.

Run `g++ -std=c++17 -O2 -Wall -Wextra tests.cpp -o /tmp/relay && /tmp/relay`. Make a genuine attempt before reading reference/.
