# Review — Diverse Review Spans — Medium

Read only after attempting.

## Recognition signals
Contiguous spans and a distinct-count threshold suggest a sliding window. Adding an event cannot decrease distinct count; removing an event cannot increase it. At-least queries can be easier by counting their complement.

## Brute force vs optimal
Start a new HashSet for every left endpoint, extend right and count qualifying spans, giving expected O(n²) time and O(n) space. Instead count spans with at most k-1 distinct IDs. There are n(n+1)/2 nonempty spans; subtract the invalid count. Handle k=0 separately.

## Invariant and proof
After shrinking for each right, freq contains exactly the positive counts in [left,right]; left is the smallest start making that window have fewer than k distinct IDs (or right+1 for an empty window). Any later start also works. Earlier starts were rejected and cannot become valid as right moves forward. Exactly right-left+1 nonempty invalid spans end at right. Sum once per right, then take the complement. Each valid span is counted once by its endpoint.

For [4,4,7,4], k=2: the invalid suffix counts per endpoint are 1,2,1,1 = 5. Total 10; answer 5. Notice that removing the first 4 leaves one 4 still in the map; only removing the last 4 reduces distinct count.

## Complexity
Expected O(n) time with HashMap operations (each pointer advances at most n times), O(min(n,k)) entries for k>0. The answer may reach 20,000,100,000 at n=200,000; promote to long before multiplication. Java hash-table operations are not unconditional worst-case O(1).

## Common mistakes
Clearing all counts when a window violates the condition; using a set rather than tracking multiplicities; retaining zero-count keys; off-by-one for k=1 and empty window; counting only maximal windows; overflowing int. A direct approach can instead shrink until the window becomes invalid and count left qualifying starts for each right.

## CS61B connections
Hash tables, equality, load factor, amortized pointer movement and loop invariants. Map.merge increments counts; get retrieves existing counts; remove deletes the key. The key set represents the distinct IDs only if all stored counts are positive.
