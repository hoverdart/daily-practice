import java.util.*;
public class Solution {
    public static int[] firstIndices(int[] readings, int[] thresholds) {
        int[] ans = new int[thresholds.length];
        for (int i = 0; i < thresholds.length; i++) {
            int lo = 0, hi = readings.length;
            while (lo < hi) {
                int mid = lo + (hi - lo) / 2;
                if (readings[mid] < thresholds[i]) lo = mid + 1;
                else hi = mid;
            }
            ans[i] = lo == readings.length ? -1 : lo;
        }
        return ans;
    }
}
