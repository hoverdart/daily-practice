# Review — Handoff Repetition Budget

## Recognition
Contiguous longest valid span, a nonnegative budget, and a cost that cannot increase when removing elements. This is a monotonic feasibility condition, unlike arbitrary signed-sum windows.

## Brute force
Enumerate start/end and maintain a set for each start. Cost = length - distinct count. Expected O(n²) with hashing, O(d) space. A literal recount of each candidate is cubic.

## Optimal
Maintain counts for exactly [left,right], and excess = sum over IDs max(0,count-1). Adding an ID with previous count >0 increases excess; removing an ID with old count >1 decreases it. Erase zero-count entries. Expand right once per event; shrink while invalid. The first valid left gives the longest feasible span ending at right. Any earlier left discarded previously remains invalid after further expansion because excess cannot decrease by adding events. Every feasible span has an endpoint considered, so the maximum over endpoints is globally optimal.

Trace [4,4,7,4,8], k=1: excess after first three is 1. Fourth makes 2; remove first 4 (old count 3), giving excess 1 and left=1. Add 8 at no cost, best length 4. Note removing a singleton changes distinct count but not excess.

## Complexity
Expected O(n) time: left and right each advance at most n times. O(d) auxiliary space (distinct IDs in window; worst O(n)). Hashing does not give unconditional worst-case constant time; a tree map yields O(n log d).

## Common mistakes
- Counting duplicate *types* instead of occurrences beyond the first.
- Decrementing excess when removing a singleton.
- Using if instead of while; a singleton removal may not restore validity.
- Resetting the whole window on failure.
- Using size_t for signed arithmetic or keeping invalidated iterators after erase.

## CS61B connections
Hash tables and amortized reasoning, array indexing, two-pointer traversal and loop invariants. In C++, postincrement returns the old count and erase(it) invalidates that iterator. Try rewriting with explicit before/after counts. Compare fixed-length windows and variable-length windows.
