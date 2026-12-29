import java.util.*;
public class TestSolution {
    static int checks;
    static long oracle(int[] a, int k) {
        long count = 0;
        for (int i = 0; i < a.length; i++) {
            Set<Integer> s = new HashSet<>();
            for (int j = i; j < a.length; j++) { s.add(a[j]); if (s.size() >= k) count++; }
        }
        return count;
    }
    static void check(int[] a, int k, long want) {
        int[] original = a.clone(); long got = Solution.reviewSpans(a,k);
        if (got != want || !Arrays.equals(a,original)) throw new AssertionError("expected " + want + " got " + got);
        checks++;
    }
    public static void main(String[] args) {
        check(new int[]{4,4,7,4},2,5);
        check(new int[]{},0,0);
        check(new int[]{9,9,9},1,6);
        check(new int[]{9,9,9},2,0);
        check(new int[]{1,2,3},0,6);
        check(new int[]{Integer.MIN_VALUE,Integer.MAX_VALUE},2,1);
        Random r = new Random(292);
        for (int t = 0; t < 500; t++) {
            int[] a = new int[r.nextInt(35)];
            for (int i = 0; i < a.length; i++) a[i] = r.nextInt(9)-4;
            int k = r.nextInt(12); check(a,k,oracle(a,k));
        }
        int n = 200000; int[] a = new int[n];
        for (int i = 0; i < n; i++) a[i] = i;
        check(a,2,(long)n*(n-1)/2);
        check(a,n+1,0);
        System.out.println("Passed " + checks + " checks");
    }
}
