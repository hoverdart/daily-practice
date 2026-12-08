# Exact Diversity Recovery Spans — solution notes

## Recognition signals
Exactly k distinct is not directly monotone under shrinking: removing a value may turn a valid window invalid. At most k is monotone, so count two nested sets and subtract. A minimum length is a second restriction on valid starting positions, not a reason to reset the window.

## Brute force versus optimal
Enumerate every start and extend every end, updating a set: expected O(n²) time and O(n) space. Instead define F(k) as the number of subarrays of length >= minLength with at most k distinct values. The answer is F(k)-F(k-1), since every window counted in F(k-1) is also in F(k).

## Invariant and proof
For each right endpoint, maintain a frequency map for [left,right] with no zero counts. Shrink while the number of keys exceeds k. After shrinking, left is the smallest valid start; every later start has a subset of its distinct IDs. Every earlier start violates the quota: it was removed when invalid and adding later elements cannot make it valid. The length restriction adds start <= right-minLength+1. Thus the count of eligible starts is max(0,right-minLength+2-left). Sum over right endpoints. F(0)=0 for nonempty windows. This proves both the counting formula and the subtraction.

Example [1,2,1,3], k=2, minLength=2: contributions to F(2) are 0,1,2,1; F(1)=0. For [7,7,7], k=1, minLength=2, contributions are 0,1,2.

## Complexity
Two passes, each with at most n right advances and n left advances: expected O(n) time and O(min(n,k+1)) auxiliary map space, excluding input. Use long for the sum: n(n+1)/2 is 20,000,100,000 at n=200,000.

## Common mistakes
Counting exactly k by simply shrinking until equal, leaving zero-frequency keys in the map, using if instead of while, forgetting the inclusive endpoint +1, counting empty windows in F(0), and using int for totals. In Java use merge(x,1,Integer::sum) or getOrDefault; remove the key on the 1→0 transition.

## CS61B connections
Hash table ADT, expected lookup cost, two-pointer amortized reasoning, invariant-based loop correctness. The October 5 attempt specifically identified frequency-map purpose and window recovery as weak; explain each map update before coding.
