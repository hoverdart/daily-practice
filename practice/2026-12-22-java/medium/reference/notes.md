# Repeated-Signal Inspection Windows: reference notes

Read only after attempting.

## Recognition
Every window has the same width; adjacent windows differ by one outgoing and one incoming reading. A frequency threshold of two is a property of distinct IDs, not the number of duplicate occurrences.

## Brute force vs optimal
Build a new frequency map for each window and scan its counts: O(nw) expected time. Reuse the map, updating only the entries that change. Track the number of IDs whose count is >=2 separately so no full-map scan is needed.

## Invariant and proof
After the add and possible removal at right, counts contains exactly the positive frequencies in indices max(0,right-width+1)..right. duplicates equals the number of map entries >=2. Adding changes that number only on 1->2; removing changes it only on 2->1. These transitions also work when the incoming and outgoing IDs are equal. Count a window only once it has width items. Every possible starting index corresponds to one such right endpoint, so counting is exhaustive and has no duplicates.

## Complexity
O(n) expected time using a hash map; each element is inserted once and removed at most once. O(min(n,width)) auxiliary space (the transient add can contain width+1 distinct keys, still O(width)). Answer <=n, so int suffices.

## Common mistakes
Counting 3->4 as another repeated ID; subtracting for 3->2; retaining zero-count keys; counting incomplete initial windows; reading a missing outgoing key; treating width>n as a valid window. Trace [1,1,1,2,2] with width 3: repeated-count values are 1,1,1, although the actual repeated ID changes.

## CS61B connections
HashMap equality, load factor and expected lookup cost, sequence invariants, amortized cost. A fixed window is a gentler prerequisite for variable-width windows. Explain why a full map recount is unnecessary before moving on.
