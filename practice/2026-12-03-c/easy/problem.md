# Rotate the Maintenance Queue — Easy

A maintenance scheduler stores ticket IDs in an array. After k tickets have been deferred, rotate the queue left by k positions, wrapping the removed prefix to the end. Mutate the given array in place; do not allocate another array.

## API
```c
void rotate_queue(int *a, int n, long long k);
```
- 0 <= n <= 200000; 0 <= k <= 10^18.
- Ticket IDs are arbitrary int values; duplicates are allowed.
- a may be NULL only when n == 0. Empty input is a no-op.
- Aim for O(n) time and O(1) auxiliary space.

## Examples
- [8,3,3,9,2], k=2 -> [3,9,2,8,3]
- [1,2,3], k=7 -> [2,3,1]
- [4], k=100 -> [4]
- [], k=5 -> []

## Interview prompt
What is the effective rotation when k exceeds n? How can you preserve relative order within both parts while moving them without a temporary array?

