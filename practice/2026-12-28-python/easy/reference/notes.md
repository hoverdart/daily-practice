# Review — Shelf Range Counts

Read after attempting.

## Recognition signals
Sorted input, many independent queries, duplicate values, inclusive endpoints. Rather than search for an arbitrary match, locate two insertion boundaries.

## Brute force vs optimal
Scanning n IDs per query costs O(nq) time and O(1) auxiliary space excluding the q output entries. Sorting again is unnecessary. For each range find L = first index whose value is >= lo and R = first index whose value is > hi. Every index in [L,R) satisfies the query and no index outside does, so R-L counts all copies. In [1,2,2,5] for [2,2], L=1 and R=3.

Binary search invariant for the lower bound: values before left are < target, values at/after right are >= target. Start left=0,right=n; if a[mid]<target move left=mid+1, otherwise right=mid. For upper bound use <= in the condition. Python bisect_left and bisect_right implement these boundaries. Time O(q log(n+1) + q), auxiliary O(1) excluding O(q) output. For arbitrarily ordered queries this is a natural comparison-based approach; offline sorting and sweeping may be worth considering for special workloads.

## Common mistakes
Using a set loses duplicates; using two lower bounds excludes copies exactly at hi; returning an index instead of count; trying to read a[n]; assuming the endpoints are present. Trace empty input and all-equal input.

## CS61B connection
Array random access, ordered search, logarithmic halving, invariants, and distinction between set semantics and multiset semantics. Compare with tree range queries: rank-augmented balanced trees can support dynamic inserts, whereas this static array has excellent locality.
