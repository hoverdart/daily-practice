# Reasoning — Shortest Signed Recovery Burst

## Recognition signals
"Shortest contiguous segment", "sum at least target", and signed input. Unlike a nonnegative sum window, removing the left element may increase the sum and adding an element may decrease it. For [-1,2], target 2, a window that only shrinks once its sum reaches the target would miss the singleton [2].

## Brute force → optimal
For every start, scan right until a valid sum is found: O(n²) time, O(1) extra space. Prefix sums P convert the condition for [l,r) to P[r]-P[l] >= target. We want the latest qualifying l for every r, without scanning all earlier prefixes. A deque stores only undominated candidate start indices. Maintain increasing indices and strictly increasing prefix values.

## Invariants and proof
1. The front has the smallest prefix among retained indices. While P[r]-P[front] >= target, record length r-front and pop it. Any later endpoint for that same start is longer, so it cannot improve the recorded answer.
2. If P[back] >= P[r], the new index r dominates back for future endpoints: it starts later and has a prefix no larger, hence every future burst using r is at least as large in sum and strictly shorter. Pop back until prefixes increase.
3. Append r only after querying earlier starts, ensuring nonempty bursts. Every discarded index is either already paired with its earliest qualifying endpoint or dominated by a later index. Thus an optimal answer is never lost.

Example P for [2,-1,2] is [0,2,1,3]. Index 1 (P=2) is dominated by index 2 (P=1); at index 3, index 0 qualifies for length 3. No later start qualifies.

## Complexity
Each of n+1 indices enters and leaves at most once. O(n) time (amortized), O(n) space for the prefix and deque, with input-reading lower bound Omega(n). Prefix magnitude can be 2×10^14: use long long before arithmetic.

## Common mistakes
- Ordinary sum-based two-pointer shrinking on signed input.
- Storing only prefix values rather than indices (loses length).
- Reversing the back-dominance inequality or popping only once instead of while.
- Keeping equal older prefixes; they are dominated by later equal ones.
- Using int for prefix sums or skipping P[0].

## CS61B connections
Deque ADT, circular-array deque implementations, amortized analysis, and prefix array indexing. This is a monotonic deque extension of two pointers: a candidate queue replaces the single left boundary because valid windows are no longer monotone in their length.
