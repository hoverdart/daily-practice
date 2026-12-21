# First Free Workshop Badge — Easy

A workshop reserves positive integer badge numbers. Given a list of badge numbers already present in the system, return the smallest positive integer not reserved. Duplicate entries and nonpositive legacy values may occur; do not modify the input.

Implement `first_free(badges: list[int]) -> int`.

Examples:
- [4, 1, 2, 2, -9] -> 3
- [0, -2, 8] -> 1
- [3, 1, 2] -> 4
- [] -> 1

Constraints: 0 <= len(badges) <= 200,000; each value lies in [-10^9, 10^9]. Aim for linear time; auxiliary space is allowed. Explain why the result is bounded by the input length plus one.
