# Minimum Context Span
Medium · C11 · 30–40 minutes

A chronological context log stores category IDs. Find the length of the shortest contiguous span containing at least k distinct categories. Return -1 if impossible. For k=0 the empty span is allowed and the answer is 0.

Implement:
```c
int shortest_span(const int *ids, int n, int k);
```

Examples:
- [1,1,2,3,1], k=3 -> 3.
- [3,3,4,4,5], k=3 -> 4.
- [8,8,8], k=2 -> -1.
- [], k=0 -> 0.

Constraints: 0 <= n,k <= 200,000; 0 <= ids[i] <= 65,535. Input may be NULL when n=0. Do not modify input. Assume sufficient memory. Aim for O(n + U) time with U=65,536.

Run `cc -std=c11 -O2 -Wall -Wextra tests.c -o /tmp/run_medium && /tmp/run_medium` from this directory.
