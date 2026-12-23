# Collision-Budget Trace (Medium)

A diagnostics trace is an array of event IDs. In any contiguous nonempty span, a collision is an unordered pair of different positions holding equal IDs. An ID appearing three times contributes three collisions; an ID appearing four times contributes six. Given a nonnegative collision budget k, return the number of nonempty spans with at most k collisions.

Implement `long long countQuietSpans(const std::vector<int>& ids, long long k)`. Do not modify ids.

Examples:
- [7,7,7], k=1 -> 5 (three singletons and two length-two spans).
- [1,2,1,2], k=0 -> 7 (four singletons and three adjacent unequal pairs).
- [9,9], k=10 -> 3.
- [], k=0 -> 0.

Constraints: 0 <= n <= 200,000; IDs are arbitrary signed 32-bit integers; 0 <= k <= 10^12. Aim for expected O(n) time. Return a 64-bit answer.
