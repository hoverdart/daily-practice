# Reasoning — Double-Verified Audit Windows

## Recognition
Contiguous windows, a monotone frequency requirement, and counting rather than optimizing length suggest a sliding window plus arithmetic. The bounded ID universe makes a direct-address frequency array simpler than a hash table.

## Brute force
Enumerate every start, extend every permitted end, and test all q required frequencies. O(nLq + nU) time if a fresh frequency array is cleared per start; O(U) memory. Tracking missing incrementally inside that nested loop improves the inner test but still enumerates O(nL) windows.

## Optimal invariant
Maintain counts for [left,right], with irrelevant IDs marked -1. missing is the number of required IDs with count <2. Adding a required ID changes missing only on 1->2; removing changes it only on 2->1. After adding right, shrink while missing==0. Since removing elements never improves coverage, after the loop [left,right] is invalid, every start >=left is invalid, and every start <left is valid for this right endpoint. The latter statement holds inductively: discarded starts were valid at the time of removal and adding more events cannot invalidate them. Because q>=1, shrinking stops even if the window becomes empty.

The length cap requires start >= right-L+1 and >=0. So eligible starts form [max(0,right-L+1),left-1], whose cardinality is max(0,left-max(0,right-L+1)). Each window is counted at its unique right endpoint. No enumeration needed.

Example a=[1,2,1,2,1], required 1 and 2, L=4:
- right=0,1,2: no coverage; contribution 0.
- right=3: [0,3] qualifies; removing index 0 breaks coverage, left=1. low=0. Add 1.
- right=4: [1,4] qualifies; removing index 1 breaks coverage, left=2. low=1. Add 1.

Time O(U+q+n) including initialization: each element enters once and leaves at most once. Space O(U). For all identical IDs with L=n, answer n(n-1)/2, which is 19,999,900,000 at n=200,000, so use long long.

## Common mistakes
- Count repeated IDs on every increment instead of only 1->2.
- Shrink to a length cap first and lose the simple monotonic coverage boundary.
- Add left rather than left-low; that includes overlong windows.
- Treat an irrelevant ID as required or decrement its -1 sentinel.
- Forget free or cast after overflowing an int product.
- Reuse a set: multiplicity matters.

## CS61B
Arrays/direct addressing versus HashMap: bounded dense IDs allow constant worst-case lookup; arbitrary sparse IDs need hashing or compression. The two moving pointers demonstrate amortized analysis. The invariant is the C equivalent of maintaining a Java map plus a count of unsatisfied keys.

