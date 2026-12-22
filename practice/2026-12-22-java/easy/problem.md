# First Qualifying Calibration Record

A laboratory maintains an array of calibration readings sorted in nondecreasing order. For each threshold in a separate array, return the zero-based index of the first reading greater than or equal to that threshold, or -1 if none exists. Queries are independent, may repeat, and may be in any order. Do not modify either input.

Example: readings = [2, 5, 5, 9], thresholds = [5, 6, 10, -1, 2] -> [1, 3, -1, 0, 0]. An empty readings array produces -1 for every query.

Constraints: 0 <= readings.length, thresholds.length <= 200,000; values may be any signed int. Aim for logarithmic time per query.

## Interface

```java
public static int[] firstIndices(int[] readings, int[] thresholds)
```

Implement in Solution.java. Run from repo root: `python scripts/run_problem.py practice/2026-12-22-java/easy`. Do not open reference/ until you have made a genuine attempt.
