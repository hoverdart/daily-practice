# Stable Sample Block — Medium

A monitoring trace contains sensor IDs. A sensor is called heavy within a block if it occurs at least three times in that block. Find the maximum length of a contiguous block containing at most k heavy sensor IDs. The empty block is allowed and has length zero.

```c
int longest_stable(const int *a,int n,int U,int k);
```
- 0 <= n <= 200000; 1 <= U <= 200000; 0 <= k <= U.
- Every ID is in [0,U). a may be NULL when n=0; do not modify it.
- Return -1 only if internal memory allocation fails.
- Target O(n+U) time and O(U) auxiliary space.

Examples:
- [1,1,1,2,2,2], U=3, k=1 -> 5.
- Same array, k=0 -> 4 (the middle four).
- [0,0,0,0], U=1, k=0 -> 2.
- Empty input -> 0.

Explain when a sensor becomes or stops being heavy, and why it is safe to discard a candidate starting index.
