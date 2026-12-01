# Smallest Diverse Recovery Block

A recovery log is an array of signed integer event IDs. A nonempty contiguous block qualifies when it contains at least D distinct IDs and at least R distinct IDs appearing two or more times *within that same block*. An ID appearing five times counts as one repeated ID, not four. Find the minimum qualifying block length, or -1 if no block qualifies.

Implement `public static int shortestBlock(int[] ids, int D, int R)`. Do not mutate ids.

Constraints: 0 ≤ ids.length ≤ 200,000; any Java int ID; 1 ≤ D ≤ 200,000; 0 ≤ R ≤ 200,000. R need not be smaller than D.

Examples:
- [4, 7, 4, 8, 7], D=3, R=2 → 5.
- [1, 2, 2, 3, 3, 4], D=2, R=2 → 4 (the block [2,2,3,3]).
- [8, 9, 8], D=2, R=0 → 2.
- [6, 6, 6], D=1, R=2 → -1.
- [], D=1, R=0 → -1.

Target expected O(n) time with O(number of distinct IDs) auxiliary space. Run `javac Solution.java TestSolution.java && java TestSolution`.
