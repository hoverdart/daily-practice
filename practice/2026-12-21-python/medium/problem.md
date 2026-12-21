# Quiet Upload Span — Medium

A client sends a sequence of upload batches. Each batch has an event ID and a nonnegative processing cost. A contiguous span is acceptable if its total processing cost is at most budget and it contains at most k distinct event IDs.

Return the maximum length of an acceptable span. The empty span has length zero. Do not mutate either input list.

Implement `quiet_span(ids: list[int], costs: list[int], budget: int, k: int) -> int`.

Examples:
- ids=[7,8,7,9,9], costs=[2,1,2,3,0], budget=5, k=2 -> 3 (the first three batches).
- ids=[4,4,8], costs=[0,0,0], budget=0, k=1 -> 2.
- ids=[1], costs=[1], budget=0, k=2 -> 0.

Constraints: equal list lengths, 0 <= n <= 200,000; IDs are signed 32-bit integers; 0 <= costs[i] <= 10^9; 0 <= budget <= 10^15; 0 <= k <= n+1. Aim for O(n) expected time.
