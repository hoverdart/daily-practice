# Double-Verified Audit Windows — Medium

A log records IDs in [0,U). A distinct list of required IDs represents sensors that must each report at least twice in a valid audit window. Count all nonempty contiguous windows satisfying that condition and whose length is at most L. Windows are distinguished by their start and end indices.

## API
```c
long long count_verified(const int *a,int n,int U,
                         const int *required,int q,int L);
```
- 0 <= n <= 200000, 1 <= U <= 200000, 1 <= q <= U.
- required contains q distinct IDs in [0,U); a contains n IDs in [0,U).
- 0 <= L <= n (L=0 admits no nonempty window).
- a may be NULL when n=0; required is valid. Do not modify inputs.
- Return -1 only if an internal allocation fails.
- Target O(n+U+q) time, O(U) auxiliary memory. Use a 64-bit result.

## Examples
- a=[1,2,1,2,1], U=3, required=[1,2], L=4 -> 2 (indices [0,3] and [1,4]).
- a=[1,1,1,1], U=2, required=[1], L=3 -> 5 (3 length-two and 2 length-three).
- a=[0,1,0], U=2, required=[1], L=3 -> 0.
- Empty input -> 0.

## Interview prompt
For a fixed right endpoint, which starting indices satisfy the frequency condition? How does the length cap change that set? Explain why you need not enumerate each valid window.

