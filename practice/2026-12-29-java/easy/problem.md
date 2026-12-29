# Compact Issue Activity History — Easy

An issue tracker exports two parallel arrays: sorted issue IDs and activity values. Within each run of equal IDs the records are in chronological order. Keep only the latest k records for each issue, preserving their original relative order. Compact both arrays in place so that the retained records occupy the first m entries, and return m. Entries beyond m are irrelevant.

Implement `public static int retainLatest(int[] ids, int[] values, int k)`. Arrays are distinct objects of equal length. Values and IDs can be any signed 32-bit integers. No new arrays, collections or recursion; target O(n) time and O(1) auxiliary space. 0 ≤ n,k ≤ 200,000. k = 0 retains nothing.

Example: ids = [1,1,1,4,4,7], values = [10,11,12,40,41,70], k = 2. Return 5; the prefixes are [1,1,4,4,7] and [11,12,40,41,70].

Run `javac Solution.java TestSolution.java && java TestSolution` in this folder. Make a genuine attempt before opening reference/.
