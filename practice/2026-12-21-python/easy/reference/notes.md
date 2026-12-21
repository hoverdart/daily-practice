# Review — First Free Workshop Badge

Recognition: missing integer, repeated membership queries, no need to sort or preserve ordering. The range of input values is much larger than n, so allocating by maximum value is wasteful.

Brute force: test candidate 1, then 2, and so on with a full list scan. At most n+1 candidates, O(n^2) worst-case time, O(1) extra space. Sorting a copy gives O(n log n) time. A hash set gives expected O(n) time and O(n) space; a boolean array of length n+1 gives deterministic O(n) time and space.

Proof: n elements cannot cover all n+1 distinct positives 1..n+1. Values outside 1..n cannot influence whether a candidate 1..n is missing. After creating the set, inspect candidates in increasing order; when x is missing, every smaller positive has been seen in the set, so x is the minimum. If all n present, n+1 is absent. This meets the linear worst-case input-reading lower bound in the standard model (hashing bound expected).

Common mistakes: start at 0; infer from max; count duplicates as distinct; sort in place despite the no-mutation contract; allocate a billion booleans; confuse Python set.add and list.append.

CS61B: HashSet membership and expected constant-time lookups, resizing/load factor, cost models, arrays vs hash tables. Try the boolean-array version after the attempt as a tradeoff exercise.
