# Handoff Repetition Budget
Medium · C++17 · 30–40 min

An event stream contains integer responder IDs. In a contiguous nonempty span, each distinct ID's first occurrence costs zero; every additional occurrence of that ID costs one. Given budget k, return the length of the longest span with total cost at most k. For empty input return 0.

Implement:
```cpp
int longestHandoff(const std::vector<int>& ids, int k);
```

Examples:
- [4,4,7,4,8], k=1 -> 4 (span [4,7,4,8]).
- [1,1,2,2], k=0 -> 2.
- [2,2,2], k=2 -> 3.
- [], k=0 -> 0.

Constraints: 0 <= n <= 200,000; 0 <= k <= 200,000; IDs signed 32-bit; do not mutate input. Aim for expected O(n) time; do not enumerate every span.

Run `g++ -std=c++17 -O2 -Wall -Wextra tests.cpp -o /tmp/handoff && /tmp/handoff`. Complete attempt.md before reading reference/.
