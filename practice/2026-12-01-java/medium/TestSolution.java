import java.util.Arrays;
import java.util.HashMap;
import java.util.Random;

public class TestSolution {
    static int checks;
    static int oracle(int[] a, int d, int r) {
        int best = a.length + 1;
        for (int l = 0; l < a.length; l++) {
            HashMap<Integer,Integer> f = new HashMap<>();
            for (int h = l; h < a.length; h++) {
                f.merge(a[h], 1, Integer::sum);
                int repeated = 0;
                for (int c : f.values()) if (c >= 2) repeated++;
                if (f.size() >= d && repeated >= r) best = Math.min(best, h-l+1);
            }
        }
        return best > a.length ? -1 : best;
    }
    static void check(int[] a, int d, int r, int expected) {
        int[] copy = a.clone();
        int got = Solution.shortestBlock(a,d,r);
        if (got != expected || !Arrays.equals(a,copy))
            throw new AssertionError("D="+d+" R="+r+" expected="+expected+" got="+got);
        checks++;
    }
    public static void main(String[] args) {
        check(new int[]{4,7,4,8,7},3,2,5);
        check(new int[]{1,2,2,3,3,4},2,2,4);
        check(new int[]{8,9,8},2,0,2);
        check(new int[]{6,6,6},1,2,-1);
        check(new int[]{},1,0,-1);
        check(new int[]{Integer.MIN_VALUE,Integer.MAX_VALUE,Integer.MIN_VALUE},2,1,3);
        check(new int[]{1,1,1,2,2},1,2,4);
        check(new int[]{0},1,0,1);
        Random rng = new Random(20261202L);
        for (int t = 0; t < 1600; t++) {
            int[] a = new int[rng.nextInt(25)];
            for (int i = 0; i < a.length; i++) a[i] = rng.nextInt(9)-4;
            int d = 1+rng.nextInt(8), r = rng.nextInt(7);
            check(a,d,r,oracle(a,d,r));
        }
        int[] a = new int[200000];
        for (int i = 0; i < a.length; i++) a[i] = i/2;
        check(a,100000,100000,200000);
        check(a,1,0,1);
        check(a,100001,0,-1);
        System.out.println("PASS medium: " + checks + " checks");
    }
}
