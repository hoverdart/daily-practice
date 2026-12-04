# Recognition and optimal reasoning

## Recognition signals
A longest contiguous segment with a nonnegative budget, where adding events never lowers cost and deleting events never raises cost, suggests a sliding window. The fee is per extra occurrence, not per distinct repeated ID. A window with count c of ID x contributes max(0,c-1)*penalty(x).

## Brute force vs optimal
Enumerate each starting position and extend the right endpoint while updating counts and cost. This takes O(n²) expected time and O(U) auxiliary space for U distinct IDs. Recomputing counts for each pair can be cubic.

For linear time maintain left, right, a Map of frequencies, and excess, the exact deletion cost. Adding an ID already present adds its penalty; adding a new ID costs zero. Removing an ID with old frequency >1 saves its penalty; removing its only occurrence changes nothing. Shrink while over budget. Each right endpoint then supplies its longest feasible window. Save the answer only on strictly greater length.

Trace with a=5, b=2, c=8, budget=2:
- a,b,b: cost 2, length 3.
- Add a: cost 7; remove first a (old count 2), cost 2, left becomes 1.
- Add c: cost remains 2, length 4, answer [1,5].

## Correctness invariant
After processing right, counts equals the multiplicities in [left,right] and excess is exactly the sum of all duplicate penalties. Every left index removed previously was infeasible for its then-current right endpoint; extending that same interval cannot decrease cost. Therefore it remains infeasible. The first feasible left is the earliest feasible left, so its window is longest for this right. Maximizing over right endpoints yields the global optimum. As right increases, a later equal-length candidate has a later start; strict improvement preserves the earliest tie.

## Complexity
Each element enters and leaves at most once: expected O(n) time (Map lookup/update assumed expected constant for bounded-length IDs), O(U) auxiliary space, O(1) output. Total cost is bounded by n*10^9 ≤ 2*10^14, below Number.MAX_SAFE_INTEGER. No bitwise arithmetic on costs.

## Common mistakes
- Charging for the first occurrence or charging only once when frequency reaches 2.
- Removing an ID without accounting for its old frequency.
- Resetting the whole window rather than moving left one step at a time.
- Using a plain object with special keys such as "__proto__".
- Updating on >= and inadvertently selecting a later tie.
- Confusing endExclusive with the inclusive right index.

## CS61B connections
Hash maps, amortized analysis (each pointer moves monotonically), exact data structure invariants and testing. This deliberately revisits the October 5 frequency-map and shrinking difficulties, but changes the objective from counting/threshold windows to weighted excess and a tie-broken range.
