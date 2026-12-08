import java.util.*;
public class TestSolution {
    static int checks;
    static long oracle(int[] a,int k,int m){
        long count=0;
        for(int l=0;l<a.length;l++){
            Set<Integer> s=new HashSet<>();
            for(int r=l;r<a.length;r++){
                s.add(a[r]);
                if(s.size()==k && r-l+1>=m) count++;
            }
        }
        return count;
    }
    static void check(int[] a,int k,int m,long expected){
        int[] copy=a.clone();
        long got=Solution.countSpans(a,k,m);
        if(got!=expected || !Arrays.equals(a,copy))
            throw new AssertionError("k="+k+" m="+m+" expected="+expected+" got="+got);
        checks++;
    }
    public static void main(String[] args){
        check(new int[]{1,2,1,3},2,2,4);
        check(new int[]{7,7,7},1,2,3);
        check(new int[]{1,2,3},2,3,0);
        check(new int[]{},1,1,0);
        check(new int[]{Integer.MIN_VALUE,Integer.MAX_VALUE,Integer.MIN_VALUE},2,1,3);
        check(new int[]{1,1},3,1,0);
        check(new int[]{1,2},1,3,0);
        check(new int[]{0,0,0},1,1,6);
        Random rng=new Random(1209);
        for(int t=0;t<900;t++){
            int[] a=new int[rng.nextInt(26)];
            for(int i=0;i<a.length;i++) a[i]=rng.nextInt(9)-4;
            int k=1+rng.nextInt(11),m=1+rng.nextInt(30);
            check(a,k,m,oracle(a,k,m));
        }
        int[] a=new int[200000];
        check(a,1,1,20000100000L);
        check(a,1,200000,1);
        System.out.println("Passed "+checks+" checks");
    }
}
