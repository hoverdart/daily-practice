# Balanced Checkout Streaks — Medium

An inventory audit records signed changes to the number of copies available: positive for arrivals, negative for removals, zero for no net change. An audit streak is a nonempty contiguous segment whose changes sum exactly to target. A streak is eligible only when its length is at most limit.

Implement `count_spans(events, target, limit)`. Count every eligible segment by its start and end indices; identical contents at different positions are separate segments. Do not modify events.

Examples:
- events=[3,-2,3], target=1, limit=2 -> 2 (first two and last two)
- events=[0,0,0], target=0, limit=2 -> 5
- limit=0 -> 0, regardless of target.

Constraints: 0 <= n <= 200,000, 0 <= limit <= n, each change in [-10^9,10^9], target in [-10^15,10^15]. Aim for expected linear time and memory proportional to the permitted history rather than the entire log. Python integers may exceed 32 bits.

Run `python tests.py`. Record your attempt before opening reference/.
