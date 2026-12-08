import java.util.*;
public class TestSolution {
    static int checks;
    static int[] oracle(int[] a, int k) {
        TreeSet<Integer> seen = new TreeSet<>();
        int[] out = new int[a.length];
        for (int i = 0; i < a.length; i++) {
            seen.add(a[i]);
            out[i] = -1;
            if (seen.size() >= k) {
                Iterator<Integer> it = seen.iterator();
                for (int j = 1; j < k; j++) it.next();
                out[i] = it.next();
            }
        }
        return out;
    }
    static void check(int[] a, int k, int[] expected) {
        int[] copy = a.clone();
        int[] got = Solution.thresholds(a, k);
        if (!Arrays.equals(got, expected) || !Arrays.equals(a, copy))
            throw new AssertionError("k="+k+" expected="+Arrays.toString(expected)+" got="+Arrays.toString(got));
        checks++;
    }
    public static void main(String[] args) {
        check(new int[]{8,3,8,5,2,3},2,new int[]{-1,8,8,5,3,3});
        check(new int[]{4,4,4},2,new int[]{-1,-1,-1});
        check(new int[]{9,0,7},1,new int[]{9,0,0});
        check(new int[]{},5,new int[]{});
        check(new int[]{Integer.MAX_VALUE,0,Integer.MAX_VALUE},2,new int[]{-1,Integer.MAX_VALUE,Integer.MAX_VALUE});
        check(new int[]{5,4,3,5,4,2,3},2,new int[]{-1,5,4,4,4,3,3});
        Random rng = new Random(1208);
        for(int t=0;t<700;t++){
            int[] a=new int[rng.nextInt(50)];
            for(int i=0;i<a.length;i++) a[i]=rng.nextInt(30);
            int k=1+rng.nextInt(40);
            check(a,k,oracle(a,k));
        }
        int n=200000,k=100; int[] a=new int[n], expected=new int[n];
        for(int i=0;i<n;i++){a[i]=n-i;expected[i]=i<k-1?-1:a[i]+k-1;}
        check(a,k,expected);
        System.out.println("Passed "+checks+" checks");
    }
}
