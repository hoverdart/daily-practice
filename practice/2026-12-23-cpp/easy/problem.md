# Shared Lab Usage (Easy)

A lab receives unsorted reservations for the same shared device. Each reservation is a half-open interval [start,end), in whole minutes. Return the total number of minutes during which at least one reservation is active. Overlapping reservations count only once. Adjacent reservations do not introduce a gap; zero-length reservations contribute nothing. Do not mutate the input.

Implement `long long coveredMinutes(const std::vector<std::pair<int,int>>& slots)`.

Examples:
- [(4,7),(1,5),(9,11)] -> 8 (six minutes from 1 to 7, two from 9 to 11).
- [(2,2),(3,4),(4,6),(3,4)] -> 3.
- [] -> 0.

Constraints: 0 <= n <= 200,000; -2,000,000,000 <= start <= end <= 2,000,000,000. Aim for O(n log n) time; avoid allocating an array indexed by time. Use 64-bit arithmetic where necessary.
