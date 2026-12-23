# Collision-Budget Trace — Review

Recognition: contiguous spans, nonnegative pair counts, an at-most budget, and validity preserved by deleting elements. A frequency map describes the current window only, not every prefix.

Brute force: for each start extend the end while updating counts, O(n²) expected time and O(n) space. Counting every pair directly is even slower. The key improvement is that the minimal valid left boundary never moves backward.

If an ID currently has frequency f, appending it creates exactly f pairs with existing positions. Removing an occurrence from frequency f removes f-1 pairs. Update counts and pair total consistently. Shrink until pairs<=k. Every start between left and right is valid (removing cannot add pairs); every earlier start is invalid (either rejected earlier or during this iteration). Hence add right-left+1 for each right. This counts each nonempty span once by its end.

Example [7,7,7], k=1: contributions 1,2,2; the third element increases pairs from 1 to 3, then removal reduces pairs by 2. Answer 5.

Expected O(n) time: each endpoint advances at most n times and each unordered_map operation is expected constant under usual hashing assumptions. Pathological collisions can degrade to O(n²). O(d) space, d distinct IDs stored at once (map bucket storage may reflect historical maximum). A deterministic alternative uses std::map, O(n log d), or coordinate compression and frequency arrays, O(n log n).

Common mistakes: increment then add the new frequency instead of the old; subtract the old frequency on removal; count windows only when exactly k; forget the singleton case or allow empty spans; use int for pair total/answer (n(n+1)/2 may exceed 2^31-1).

CS61B: hash table load factor and collision complexity, amortized analysis, invariants, array-backed sequences. C++: operator[] inserts a missing key initialized to zero; erase iterator only after using its value. Here no stored iterator survives a possible rehash.
