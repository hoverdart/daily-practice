# Diverse Review Spans — Medium

An audit log records one reviewer ID per event in chronological order. A nonempty contiguous span is considered diverse if it contains at least k distinct reviewer IDs. Count all diverse spans, including overlapping spans. Distinct spans are distinguished by their start and end indices.

Implement `public static long reviewSpans(int[] reviewers, int k)`. Do not mutate the input. 0 ≤ n ≤ 200,000; 0 ≤ k ≤ 200,001; reviewer IDs are arbitrary signed 32-bit integers. Empty input returns zero. When k=0 all nonempty spans qualify. Aim for expected O(n) time using standard Java collections.

Example: [4,4,7,4], k=2 returns 5 (zero-based inclusive endpoints [0,2], [0,3], [1,2], [1,3], [2,3]).

Run `javac Solution.java TestSolution.java && java TestSolution` in this folder. Make a genuine attempt before opening reference/.
