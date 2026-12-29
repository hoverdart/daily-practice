import java.util.*;
public class TestSolution {
    static int checks;
    static void check(int[] ids, int[] vals, int k) {
        int[] ei = new int[ids.length], ev = new int[ids.length]; int m = 0;
        for (int i = 0; i < ids.length; i++) {
            int later = 0;
            for (int j = i + 1; j < ids.length && ids[j] == ids[i]; j++) later++;
            if (later < k) { ei[m] = ids[i]; ev[m++] = vals[i]; }
        }
        verify(ids, vals, k, ei, ev, m);
    }
    static void verify(int[] ids, int[] vals, int k, int[] ei, int[] ev, int m) {
        int got = Solution.retainLatest(ids, vals, k);
        if (got != m || !Arrays.equals(Arrays.copyOf(ids, got), Arrays.copyOf(ei, m)) ||
            !Arrays.equals(Arrays.copyOf(vals, got), Arrays.copyOf(ev, m))) throw new AssertionError("wrong compacted prefix");
        checks++;
    }
    public static void main(String[] args) {
        check(new int[]{1,1,1,4,4,7}, new int[]{10,11,12,40,41,70}, 2);
        check(new int[]{}, new int[]{}, 0);
        check(new int[]{1,2,3}, new int[]{5,6,7}, 0);
        check(new int[]{1,1,1}, new int[]{9,8,7}, 9);
        check(new int[]{Integer.MIN_VALUE,Integer.MIN_VALUE,Integer.MAX_VALUE}, new int[]{0,-1,4}, 1);
        Random r = new Random(291);
        for (int t = 0; t < 300; t++) {
            int n = r.nextInt(45); int[] ids = new int[n], vals = new int[n];
            for (int i = 0; i < n; i++) { ids[i] = r.nextInt(8)-4; vals[i] = r.nextInt(); }
            Arrays.sort(ids); check(ids, vals, r.nextInt(12));
        }
        int n = 200000; int[] ids = new int[n], vals = new int[n];
        for (int i = 0; i < n; i++) vals[i] = i;
        verify(ids, vals, 2, new int[]{0,0}, new int[]{n-2,n-1}, 2);
        System.out.println("Passed " + checks + " checks");
    }
}
