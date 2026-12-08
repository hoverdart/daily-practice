# Streaming Distinct Alert Threshold

**Difficulty:** easy · Java

A monitoring service receives nonnegative integer alert scores. After each arrival, report the kth smallest **distinct** score among all scores seen so far, or -1 if fewer than k distinct scores have arrived. Do not modify the input. Return an array with one result per arrival.

- 0 <= scores.length <= 200,000; 0 <= scores[i] <= 2,147,483,647.
- 1 <= k <= 200,000.
- Aim for O(n log(k+1)) time and O(k) auxiliary space, excluding output.

Examples:
- scores = [8,3,8,5,2,3], k = 2 → [-1,8,8,5,3,3].
- scores = [4,4,4], k = 2 → [-1,-1,-1].
- scores = [9,0,7], k = 1 → [9,0,0].
- Empty input returns an empty array.

## API

```java
public static int[] thresholds(int[] scores, int k)
```

Run from this directory: `javac Solution.java TestSolution.java && java TestSolution`. Tests target your starter; they are expected to fail until implemented. To check the reference without changing your starter, run `python scripts/check_reference.py practice/2026-12-08-java` from the repository root.
