# Fastest Alternating-Channel Dispatch

A relay network has n stations, labeled 0 through n-1. Directed links have a travel time and a channel (0, 1 or 2). A message may not traverse two consecutive links on the same channel. Changing from channel a to b also incurs a nonnegative switching cost penalty[a][b], paid before the next link. The first link has no switching cost.

Implement `long long fastestDispatch(int n, const std::vector<Link>& links, const std::array<std::array<int,3>,3>& penalty, int source, int target)` in solution.cpp. Link is a struct with fields from, to, time, channel (all int). Return the minimum total time of any valid walk from source to target, or -1 if unreachable. A zero-link walk is allowed when source equals target. Repeated vertices and links are allowed subject to the channel rule. The input is unchanged.

Constraints: 1 ≤ n ≤ 100,000; 0 ≤ links.size() ≤ 200,000; 0 ≤ travel time and each penalty ≤ 10^9; channel in {0,1,2}; valid station indices. Parallel links and self-loops are allowed. Diagonal penalties are ignored because equal-channel transitions are forbidden. Aim for near-linear time with a priority queue.

Example with zero penalties:
- n=4; links (from,to,time,channel): (0,1,1,0), (0,1,4,1), (1,3,1,0), (0,2,10,2), (2,3,2,1). source=0, target=3 → 5. The cheaper arrival at station 1 cannot take the outgoing channel 0.
- With penalty[1][0]=3, the same graph returns 8.
- n=3; links (0,1,1,0),(1,2,1,0), zero penalties, source=0,target=2 → -1.
- Add self-loop (1,1,2,1) to that graph → 4.

Run `g++ -std=c++17 -O2 -Wall -Wextra tests.cpp -o /tmp/practice-test && /tmp/practice-test`.
