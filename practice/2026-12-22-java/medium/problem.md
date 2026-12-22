# Repeated-Signal Inspection Windows

An inspection system records an array of integer sensor IDs. A window is a contiguous block of exactly width readings. A sensor is repeated in a window if its ID appears at least twice, regardless of how many more times it appears. Return how many windows contain exactly repeated distinct repeated sensor IDs. Count windows by starting position, not by their content. Do not mutate the input.

Example: ids = [4,4,4,7,7], width = 3, repeated = 1 -> 3. The windows [4,4,4], [4,4,7], [4,7,7] each have one repeated ID. With ids=[1,1,2,2], width=4, repeated=2 the answer is 1.

Constraints: 0 <= ids.length <= 200,000; 1 <= width <= 200,000; 0 <= repeated <= 200,000; IDs are arbitrary signed ints. If width exceeds the input length return 0. Aim for a single pass.

## Interface

```java
public static int countWindows(int[] ids, int width, int repeated)
```

Implement in Solution.java. Run from repo root: `python scripts/run_problem.py practice/2026-12-22-java/medium`. Do not open reference/ until you have made a genuine attempt.
