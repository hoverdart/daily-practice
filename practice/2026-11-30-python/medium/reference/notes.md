# Length-Bounded Calibration Segments — Explanation

## Recognition
Exact subarray sum with negative values suggests prefix sums, not shrinking by sum. A length restriction makes only a moving subset of prefix indices eligible. This combines a hash map with sliding-window bookkeeping.

## Brute force
Enumerate starts and extend up to hi elements, maintaining a running sum. O(n min(n,hi)) time and O(1) auxiliary space. For signed values, adding an element can reduce the sum, so a rule such as "shrink whenever sum > target" discards valid candidates (e.g. [4,-3] for target 1).

## Optimal reasoning
Define P[0]=0, P[j]=sum(readings[:j]). A segment [i,j) qualifies iff P[i]=P[j]-target and j-hi <= i <= j-lo. Iterate j from 1 to n. Add P[j-lo] when its index is nonnegative. Remove P[j-hi-1] when nonnegative, deleting the map entry at zero. Add counts.get(P[j]-target,0) to the answer.

## Invariant and proof
After updates at j the dictionary contains precisely the multiset of prefixes at indices max(0,j-hi) through j-lo (empty if j<lo). The interval shifts one step at each iteration, so one index can enter and one can leave. Matching prefix values correspond one-to-one to qualifying start indices. Every segment has exactly one exclusive end, so it is counted once.

Example [0,0,0], lo=1, hi=2: eligible zero-prefix multiplicities at j=1,2,3 are 1,2,2; sum 5.

## Complexity
O(n) expected time with Python hash maps, O(n) auxiliary space for prefix array and up to min(n,hi-lo+1) active distinct keys. A bounded ring of recent prefixes can reduce prefix storage to O(min(n,hi+1)), but the reference favors clarity. Linear time is optimal in the worst case of reading all inputs.

## Mistakes
Off-by-one removal (j-hi is still eligible), missing P[0], adding a prefix too early, using a set, failing to handle lo>n, and using sum-monotonic shrinking. Python's dict.get avoids inserting an absent queried key, unlike defaultdict indexing. Python integers also avoid fixed-width count overflow.

## CS61B connection
Hash-map multiplicities, amortized updates, array prefix summaries, loop invariants, and sliding-window extensions. Explain what the dictionary represents before coding.
