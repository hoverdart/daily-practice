import java.util.*;
public class TestSolution {
    static int checks;
    static int[] oracle(int[] a, int[] q) {
        int[] out = new int[q.length]; Arrays.fill(out,-1);
        for(int i=0;i<q.length;i++) for(int j=0;j<a.length;j++)
            if(a[j]>=q[i]) { out[i]=j; break; }
        return out;
    }
    static void check(int[] a,int[] q,int[] expected) {
        int[] ac=a.clone(), qc=q.clone();
        int[] actual=Solution.firstIndices(a,q);
        if(!Arrays.equals(expected,actual)||!Arrays.equals(a,ac)||!Arrays.equals(q,qc))
            throw new AssertionError("expected "+Arrays.toString(expected)+" got "+Arrays.toString(actual));
        checks++;
    }
    public static void main(String[] args) {
        check(new int[]{2,5,5,9},new int[]{5,6,10,-1,2},new int[]{1,3,-1,0,0});
        check(new int[]{},new int[]{1,2},new int[]{-1,-1});
        check(new int[]{3,3,3},new int[]{3,4,2},new int[]{0,-1,0});
        check(new int[]{Integer.MIN_VALUE,0,Integer.MAX_VALUE},new int[]{Integer.MAX_VALUE,Integer.MIN_VALUE},new int[]{2,0});
        check(new int[]{1},new int[]{},new int[]{});
        Random r=new Random(122201);
        for(int t=0;t<300;t++) {
            int[] a=new int[r.nextInt(40)],q=new int[r.nextInt(40)];
            for(int i=0;i<a.length;i++) a[i]=r.nextInt(21)-10;
            for(int i=0;i<q.length;i++) q[i]=r.nextInt(25)-12;
            Arrays.sort(a); check(a,q,oracle(a,q));
        }
        int n=200000;int[] a=new int[n],q=new int[n],out=new int[n];
        for(int i=0;i<n;i++){a[i]=2*i;q[i]=2*i-1;out[i]=i;}
        check(a,q,out);
        System.out.println("Passed "+checks+" checks");
    }
}
