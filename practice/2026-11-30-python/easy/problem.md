# Shared Maintenance Slots

Two teams publish their available maintenance slots as sorted lists of half-open integer intervals [start, end). Return every nonempty intersection between a slot from team A and a slot from team B, as a list of (start, end) tuples sorted by start.

Within each list, intervals are nonempty, sorted by start, and pairwise disjoint; adjacent intervals are allowed. Keep each intersecting pair separate even if its output touches the next output interval. Do not mutate inputs.

### Examples
- a=[(0,4),(6,9)], b=[(1,4),(5,8)] -> [(1,4),(6,8)]
- a=[(0,2)], b=[(2,3)] -> []
- a=[(0,2),(2,4)], b=[(0,4)] -> [(0,2),(2,4)]

### Constraints
- 0 <= len(a), len(b) <= 100,000
- -10^9 <= start < end <= 10^9
- Each input is a list of integer pairs.

Implement shared_slots(a,b) in solution.py. Aim for linear time plus output storage.
