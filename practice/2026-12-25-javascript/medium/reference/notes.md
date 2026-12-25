# Reference notes — Shortest Audit Evidence Span

Read only after your own attempt.

## Recognition
The solution is a contiguous interval, requirements are multiplicities, and adding items cannot break coverage. Removing items may break coverage. This is the dual of an at-most constraint: shrink while valid rather than while invalid.

## Brute force versus optimal
Enumerate O(n²) intervals, checking multiplicities by rescanning each interval: O(n³ + n²m) in a straightforward implementation. Even updating counters separately for each start can take quadratic time. Build a need map, track counts for required IDs only, and maintain missing = sum(max(need[x]-have[x],0)).

## Invariant and proof
The maps describe the current interval, and missing is the number of unsatisfied requested occurrences, not the number of missing distinct keys. Add at right; decrement missing only if the prior count was below need. While missing is zero, record a candidate and remove at left; increment missing only when the new count drops below need. Every start discarded while valid has already produced a valid interval ending no later than any future interval from that start, so cannot yield a shorter future solution. For each right endpoint the loop considers all newly valid starts that might improve the answer. Strictly improving the length preserves the earliest tie because left only increases. Empty requirement must be handled separately.

## Complexity
Expected O(n+m) with conventional hash-map constant-time operations: each endpoint advances at most n, and request construction costs m. O(d) auxiliary storage for d distinct required IDs. JS Map is specified to have average sublinear access; exact hash-table performance is engine dependent.

## Common mistakes
Treat duplicates as a set; shrink only once rather than repeatedly; update missing on every duplicate; confuse exclusive right bound; use truthiness for IDs or best index zero; forget empty request. Trace need={1:2,2:1} across [4,1,2,1,9].

## CS61B
HashMap frequency bookkeeping, two-pointer amortized analysis, invariants and unit testing. This directly revisits the October 5 difficulty with retaining and updating the window rather than resetting it.
