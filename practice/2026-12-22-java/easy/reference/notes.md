# First Qualifying Calibration Record: reference notes

Read only after attempting.

## Recognition
Sorted data plus repeated threshold queries suggests a boundary search, not equality search.

## Brute force vs optimal
A scan per query is O(nq). Binary search finds the first true position of the monotonic predicate readings[i] >= threshold, treating n as a virtual boundary. It avoids sorting queries or changing their order.

## Invariant and proof
For each iteration, every index below lo is too small and every real index at or above hi qualifies. The unknown interval [lo,hi) shrinks. If mid qualifies, hi=mid preserves the possibility that mid is first. Otherwise lo=mid+1 discards only nonqualifying readings. At termination lo=hi is the boundary; n means no real match.

## Complexity
O(q log(n+1)) time for n >= 1 (O(q) when n=0); O(1) working space, O(q) output. Each interval shrinks roughly by half.

## Common mistakes
Returning any exact match fails duplicates. Using hi=n-1 loses the virtual boundary. Comparing via subtraction can overflow signed ints. Arrays.binarySearch may return an arbitrary duplicate.

## CS61B connections
Binary search, sorted arrays, loop invariants, logarithmic cost models. Trace [5,5,5] with threshold 5 and with threshold 6 before coding.
