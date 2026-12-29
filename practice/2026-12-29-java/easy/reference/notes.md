# Review — Compact Issue Activity History — Easy

Read only after attempting.

## Recognition signals
Sorted equal-key runs, a stable in-place filter, and parallel arrays point to separate read and write positions. Chronology is already encoded in input order; sorting again would destroy that order.

## Brute force vs optimal
Count subsequent equal IDs for each record and retain it if fewer than k follow it. This takes O(n²) in one huge run. Alternatively allocate a second output array; that violates the space constraint. Instead find each maximal run [start,end) once, then copy its suffix [max(start,end-k),end) to the write position.

## Invariant and proof
Before each run, positions [0,write) contain exactly the retained records from all earlier runs, and write ≤ start. During copying, write ≤ read, so assigning the current ID/value cannot destroy any unread entry. The next run begins at end, untouched. Each run contributes exactly min(k,run length) records, in original order. Induction over runs gives the desired prefix.

## Complexity
O(n) time (each entry scanned once and copied at most once), O(1) auxiliary space. Reading all input in the worst case is necessary; e.g. an unseen boundary can change which records survive.

## Common mistakes
Keeping first k instead of last k; updating only one array; scanning while overwriting an unread run; returning the array capacity rather than the logical size; forgetting k=0 or k larger than the run. Java arrays are reference objects; mutating elements is visible to the caller, while assigning a new local array variable is not.

## CS61B connections
Array-backed lists have logical size distinct from capacity. Stable filtering resembles moving retained elements during compaction. Analyze amortized total pointer movement rather than multiplying nested loop bounds. Trace [1,1,1,4,4,7] at k=2 by recording start,end,write.
