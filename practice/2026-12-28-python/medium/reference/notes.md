# Review — Balanced Checkout Streaks

## Recognition signals
Exact sum, signed values, contiguous range, and maximum length. A normal grow/shrink window based on the sum is invalid when negative values can undo earlier changes. A bounded window of prefix sums, not a window whose sum is maintained as a monotonic predicate, is appropriate.

## Derivation
Brute force: start at every index and extend at most L positions with a running sum. O(nL) time, O(1) extra space. Define P[0]=0 and P[r]=sum(events[:r]). A segment [i,r) has sum P[r]-P[i]; length is between 1 and L precisely when max(0,r-L)<=i<=r-1. Thus each r contributes the number of eligible prior prefixes equal to P[r]-target.

Keep the prior prefix values in a FIFO deque and a frequency dictionary. Before querying for endpoint r, discard the oldest prefix if the deque has more than L entries. Invariant after eviction: the deque contains exactly P[max(0,r-L)] through P[r-1], and freq contains their multiplicities. Count matches, then append P[r] for the next iteration. The query must precede insertion so a zero-length segment is never counted, even for target=0. Induction on r establishes the invariant; each valid segment contributes once at its right endpoint.

Trace events=[0,0,0], target=0, L=2: initially deque=[0], count=1 for the first endpoint; next endpoint contributes 2; before third endpoint evict one old zero, leaving two, so it contributes 2. Answer 5. A set would wrongly collapse distinct start indices.

Time O(n) expected under hash-table assumptions; every prefix is appended once and removed at most once. Space O(min(n,L)+1) for deque/map. Reading all inputs already requires linear time. Python dict can degrade under pathological collisions.

## Mistakes
Using sum monotonicity with negatives; not seeding prefix 0; evicting after counting; inserting current prefix before counting; deleting the entire key even if other copies remain; forgetting L=0 or n=0. Use del only when count falls to zero. The reference's large all-zero tests exercise large integer answers.

## CS61B connection
Hash tables and multiplicity, deque invariants and O(1) end operations, amortized operation counting. Practice translating a mathematical equality into a lookup key and keeping two structures consistent, as with a secondary index.
