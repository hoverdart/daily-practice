import java.util.*;
public class Solution {
    public static long reviewSpans(int[] reviewers, int k) {
        int n = reviewers.length;
        long total = (long)n * (n + 1) / 2;
        if (k == 0) return total;
        Map<Integer,Integer> freq = new HashMap<>();
        int left = 0; long atMost = 0;
        for (int right = 0; right < n; right++) {
            freq.merge(reviewers[right], 1, Integer::sum);
            while (freq.size() >= k) {
                int x = reviewers[left++];
                int count = freq.get(x) - 1;
                if (count == 0) freq.remove(x); else freq.put(x, count);
            }
            atMost += right - left + 1L;
        }
        return total - atMost;
    }
}
