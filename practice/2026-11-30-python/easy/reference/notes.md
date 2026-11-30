# Shared Maintenance Slots — Explanation

## Recognition
Two sorted, disjoint sequences; need all overlapping pairs, not merged availability. Think merge-sort's two advancing cursors.

## Brute force versus optimal
Compare every A/B pair and sort positive overlaps: O(nm + k log k) time and O(k) output (plus sorting workspace), where k is output size. Sorting is avoidable by traversing pairs in start order. At each cursor pair, intersection is (max(starts), min(ends)) if start < end. Advance the interval ending first; ties can advance either or both.

## Invariant and proof
All pairs involving discarded intervals have been reported or ruled out. If A ends at or before B ends, every later B starts at or after B's end, hence cannot overlap A. The symmetric argument applies to B. Because each input is internally disjoint, reported intersections are chronologically ordered. Each step advances at least one index, and the loop stops when either list is exhausted.

## Complexity
O(n+m) time, O(1) auxiliary space excluding O(k) output. k <= n+m (each loop reports at most once). This is worst-case optimal for reading the inputs and producing the output.

## Mistakes
Using <= to detect overlap creates zero-length slots; advancing both cursors unconditionally can miss a long interval's later matches; merging touching results changes the specified pair semantics. Avoid slicing input lists.

## CS61B connection
Sorted arrays, merge-sort merge phase, loop invariants, and asymptotic analysis. Python tuples are immutable and lists support O(1) indexing.
