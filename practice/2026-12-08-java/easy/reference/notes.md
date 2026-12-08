# Streaming Distinct Alert Threshold — solution notes

## Recognition signals
A running kth-smallest query suggests a bounded heap, not sorting every prefix. Distinctness requires membership tracking, but only for retained scores.

## Brute force versus optimal
Rebuild and sort distinct prefix scores for every answer: O(n² log n) worst-case time, O(n) working space. A TreeSet with a scan to rank k improves insertion but may still spend O(k) per query and store all distinct scores. Keep the k smallest distinct scores in a max-heap and a HashSet of exactly those elements instead.

## Invariant and proof
Before k distinct values have appeared, the heap contains all distinct values. Once full, its maximum is the current kth smallest distinct value. A new retained duplicate changes nothing. A new score below the maximum replaces it; a score at or above the maximum cannot improve the answer. The maximum can only decrease after the heap fills, so previously discarded values can never become eligible later. Induction proves the invariant after every arrival.

Example k=2: [8] → [8,3] → unchanged on 8 → [5,3] → [3,2]. Output is -1,8,8,5,3.

## Complexity
Expected O(n log(k+1)) time (hash operations expected constant; heap operations logarithmic), O(min(n,k)) auxiliary space plus O(n) output. The heap stores at most k values. Java's PriorityQueue defaults to a min-heap; Comparator.reverseOrder() gives a max-heap without subtraction overflow.

## Common mistakes
Using a min-heap, storing duplicate heap entries, forgetting to remove evicted scores from the set, reporting a threshold before k distinct scores exist, or treating the set of retained scores as the set of all scores.

## CS61B connections
Binary heap swim/sink, priority queue ADT, HashSet membership and expected hashing costs, invariants and space/time tradeoffs. Explain why no global seen set is necessary.
