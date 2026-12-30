# Review — Repeat Alert Within Reach

## Recognition
Repeated equality, earliest second endpoint, and a distance constraint suggest remembering the most recent index rather than all history.

## Brute force to optimal
For every j scan backward up to reach positions: O(n min(n,reach)) time and O(1) extra space. Alternatively store last[id]. Before processing j, last contains exactly the greatest earlier index for each encountered ID. If this index is too far, all earlier occurrences are also too far. If it qualifies, it meets the tie rule; scanning j in increasing order guarantees the first qualifying pair. Otherwise update last and preserve the invariant.

Example: [5,9,1,5,5], reach 1. At j=3, last[5]=0 is too old; update to 3. At j=4, distance 1 qualifies.

## Complexity
Expected O(n) time, O(d) extra space for d distinct IDs; hash collisions can degrade worst-case time. An ordered map gives O(n log d) worst-case time. A bounded recent-window map could reduce storage with extra eviction logic, but is not required.

## Common mistakes
- Inserting before checking lets j match itself.
- Storing the first index instead of latest misses valid repeats.
- Using operator[] to test membership silently inserts index zero.
- Using strict < rather than <=, or returning a later j.
- Accidentally subtracting unsigned indices.

## CS61B connections
HashMap/HashSet, hash collisions and load factor, invariants and cost models. In C++ use find() and it->second; the vector is passed by const reference. Compare with Java HashMap.get and Python dict.get.
