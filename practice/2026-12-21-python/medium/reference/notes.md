# Review — Quiet Upload Span

Recognition: contiguous, longest, two upper bounds, costs nonnegative. Extending never decreases cost or number of distinct IDs; removing cannot increase either. This monotonicity allows one left pointer.

Brute force: enumerate all O(n^2) spans, update running sum and set while extending each start: expected O(n^2) time, O(n) space (or O(n^3) by recomputing). Optimal: dictionary of positive counts plus running sum. Extend right, then repeatedly remove left until BOTH constraints hold. Record maximum length.

Invariant after shrinking: counts exactly describes ids[left:right+1], total is its cost, both constraints hold, and left is the earliest valid start for this right. Previously discarded starts cannot become valid later because extension only increases both quantities; the shrinking loop discards only invalid starts. Therefore the remaining window is the longest valid ending at right; maximizing over all right endpoints gives the global answer. If the window becomes empty, left=right+1 and length=0, which is allowed.

Example: ids [7,8,7,9,9], costs [2,1,2,3,0], budget 5, k 2. At right=2, total=5, counts={7:2,8:1}, length=3. Adding 9 gives total=8 and three distinct IDs; removing first 7 leaves 7 still present, so continue until both constraints hold. Never reset the entire window.

Complexity: each index enters once and leaves at most once, expected O(n) time, O(min(n,k+1)) dictionary space (including the transient extra key), O(1) scalars. Input reading lower bound is linear in worst case. Hashing expected, not deterministic worst case.

Common mistakes: use if instead of while, shrink only when both conditions fail (must be OR), leave zero-count keys, confuse distinct with total count, skip zero-cost spans, reset pointers after a violation, assume this works with negative costs (monotonicity breaks).

CS61B: HashMap invariants, amortized aggregate analysis, arrays and access patterns. Python: dict.get(x,0), del counts[x], len(counts).
