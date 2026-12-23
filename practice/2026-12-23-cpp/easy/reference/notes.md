# Shared Lab Usage — Review

Recognition: union length, unsorted intervals, huge coordinate range; sorting gives a useful processing order. Half-open intervals allow touching endpoints without double counting.

Brute force: enumerate every integer minute and mark it in a set. Time proportional to sum of lengths (with hash expected constant operations), space proportional to covered minutes; infeasible across billions of coordinates. A sweep over endpoint events is another O(n log n) approach. Sorting by start and merging is simpler.

Invariant: after each processed interval, total counts every finished disjoint component, while [left,right) describes the only not-yet-counted component. Future starts cannot precede the next sorted start. If s > right, no future interval can bridge the gap; finalize the component. Otherwise extend right to max(right,e). Zero-length intervals do not affect measure, and counting touching intervals together is harmless. Flush the final component.

Time O(n log n), extra space O(n) for the non-mutating copy (sort typically uses logarithmic stack). The comparison-based general problem needs sorting-order information; an integer-specific radix approach could change the model.

Common mistakes: sorting the original input; replacing right with e for contained intervals; forgetting the last component; treating end as inclusive; subtracting int endpoints before promoting to long long.

CS61B: comparison sorting, arrays and references, loop invariants, cost models. C++: auto copies a vector here intentionally; structured bindings unpack pairs.
