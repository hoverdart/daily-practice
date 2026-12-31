# Review — Minimum Context Span

## Recognition signals
Contiguous span, minimum length, and at least k distinct IDs. Adding an element cannot reduce distinct count; removing one cannot increase it. This monotonicity permits two pointers. Bounded IDs permit direct addressing rather than implementing a C hash table.

## Brute force vs optimal
For each left endpoint, extend right and count distinct until valid. With a hash set this costs expected O(n²) time and O(min(n,U)) space; the small test oracle uses linear scans for membership and can take O(n³). The optimized scan adds each right element once, updating distinct only on frequency 0->1. While valid, record length and remove the leftmost element, updating distinct only on 1->0. A discarded left endpoint already produced a valid span; extending it in a future iteration cannot improve its length.

Invariant: freq exactly describes ids[left..right], distinct equals number of positive counters, best equals the shortest valid window encountered. Shrink until invalid; all skipped future windows starting at discarded left endpoints are longer than a recorded valid window. Thus an optimal span cannot be missed.

Trace [3,3,4,4,5], k=3: on adding 5, length 5 is valid; removing the first 3 leaves length 4 valid; removing the second 3 invalidates it. Answer 4.

## Complexity
O(n+U) time including initialization, O(U) auxiliary space (U=65536). Each endpoint advances at most n times. For unbounded IDs use a hash map (expected O(n) time). Return early for k=0 to avoid an unbounded shrink loop.

## Common mistakes
Incrementing distinct for every repeat, forgetting to decrement when a count reaches zero, shrinking only once, updating best after making a window invalid, using unsigned sentinel -1, forgetting free, or confusing shortest-at-least with longest-at-most.

## CS61B connections
Arrays as direct-address tables, hash table tradeoffs, amortized cost via total pointer advances, invariant-driven tests. Explain why the nested while is linear overall.
