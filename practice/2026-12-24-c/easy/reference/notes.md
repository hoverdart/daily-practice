# Exclusive Lab Rosters — review

Read after a genuine attempt.

## Recognition and baseline
Two sorted sequences, set semantics, ordered output, no extra memory: think merge, not a hash table. Brute force: scan the other roster for every ID and suppress duplicates; O((n+m)^2) worst case. A hash set would improve membership but require memory and a sort for ordered output.

## Optimal reasoning
Maintain i,j at the first unprocessed entries. Choose the smaller available ID x, consume its entire run in each array, and append x iff exactly one run existed. Before each iteration all IDs smaller than the next candidate are classified exactly once and the output is strictly increasing. Each input entry is consumed once; O(n+m) time, O(1) auxiliary space. This is worst-case optimal in the explicit-output model (disjoint unique lists require n+m writes).
Trace [1,1,3] vs [1,2]: consume both runs of 1, emit 2, emit 3.
C: check bounds before reading; short-circuit || and && matter. Do not use INT_MAX as an exhaustion sentinel because it is a valid ID. Do not subtract arbitrary ints in a comparator. Do not compare multiplicities; only presence. No allocation needed. Caller owns output and lengths are explicit.
CS61B: merge sort's merge step, sorted set operations, array iteration invariants and asymptotic cost models.
