# Exact Diversity Recovery Spans

**Difficulty:** medium · Java

Given an array of signed integer event IDs, count nonempty contiguous subarrays with exactly k distinct IDs and length at least minLength. Count different index ranges separately, even if their values match. Do not mutate the input.

- 0 <= ids.length <= 200,000; IDs are any Java int.
- 1 <= k, minLength <= 200,000.
- Return a long. Aim for expected O(n) time.

Examples:
- ids = [1,2,1,3], k = 2, minLength = 2 → 4 (index ranges [0,1], [0,2], [1,2], [2,3]).
- ids = [7,7,7], k = 1, minLength = 2 → 3.
- ids = [1,2,3], k = 2, minLength = 3 → 0.
- Empty input returns 0.

## API

```java
public static long countSpans(int[] ids, int k, int minLength)
```

Run from this directory: `javac Solution.java TestSolution.java && java TestSolution`. Tests target your starter; they are expected to fail until implemented. To check the reference without changing your starter, run `python scripts/check_reference.py practice/2026-12-08-java` from the repository root.
