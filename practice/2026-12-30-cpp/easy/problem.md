# Repeat Alert Within Reach
Easy · C++17 · 15–20 min

A monitor receives a chronological sequence of integer alert IDs. Return the pair of zero-based indices (i,j) with i < j, ids[i] == ids[j], and j-i <= reach. Choose the smallest possible j; among ties choose the largest i. If no such pair exists, return (-1,-1).

Implement:
```cpp
std::pair<int,int> repeatAlert(const std::vector<int>& ids, int reach);
```

Examples:
- ids=[7,3,7,7], reach=2 -> (0,2).
- ids=[5,9,1,5,5], reach=1 -> (3,4).
- ids=[2,2], reach=0 -> (-1,-1).
- ids=[], reach=4 -> (-1,-1).

Constraints: 0 <= n <= 200,000; 0 <= reach <= 200,000; IDs are signed 32-bit integers. Do not mutate input. Aim for expected linear time.

Run `g++ -std=c++17 -O2 -Wall -Wextra tests.cpp -o /tmp/alert && /tmp/alert` from this directory. Record your attempt before viewing reference/.
