# Shortest Signed Recovery Burst

A sequence of telemetry samples records signed recovery gains (positive values improve a system; negative values undo progress). Find the shortest nonempty contiguous burst whose net gain is at least a target T.

Implement `int shortestRecovery(const std::vector<int>& gains, long long target)` in solution.cpp. Return the minimum length, or -1 if no such burst exists. Do not modify gains.

Constraints: 0–200,000 samples; -10^9 ≤ each gain ≤ 10^9; 1 ≤ target ≤ 2×10^14. Use 64-bit arithmetic for cumulative gains. Aim for O(n) time and O(n) space.

Examples:
- [2,-1,2], T=3 → 3.
- [4,-5,3,3], T=6 → 2.
- [-8,-2], T=1 → -1.
- [1,2,8,-4], T=8 → 1.
- [1000000000,1000000000,1000000000], T=3000000000 → 3.

A valid burst may start anywhere. Ordinary positive-only window shrinking is not generally correct for signed inputs.

Run `g++ -std=c++17 -O2 -Wall -Wextra tests.cpp -o /tmp/practice-test && /tmp/practice-test`.
