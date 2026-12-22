import java.util.*;
public class TestSolution {
    static int checks;
    static int oracle(int[] a,int w,int k){
        int answer=0;
        for(int i=0;i+w<=a.length;i++){
            Map<Integer,Integer> counts=new HashMap<>();
            for(int j=i;j<i+w;j++) counts.merge(a[j],1,Integer::sum);
            int d=0;for(int c:counts.values()) if(c>=2)d++;
            if(d==k)answer++;
        }
        return answer;
    }
    static void check(int[] a,int w,int k,int expected){
        int[] copy=a.clone();int actual=Solution.countWindows(a,w,k);
        if(actual!=expected||!Arrays.equals(a,copy))
            throw new AssertionError(Arrays.toString(a)+" width="+w+" k="+k+" expected="+expected+" actual="+actual);
        checks++;
    }
    public static void main(String[] args){
        check(new int[]{4,4,4,7,7},3,1,3);
        check(new int[]{1,1,2,2},4,2,1);
        check(new int[]{1,2,1,2},2,0,3);
        check(new int[]{5,5,5,5},3,1,2);
        check(new int[]{5,5,5},1,0,3);
        check(new int[]{},1,0,0);
        check(new int[]{1},2,0,0);
        check(new int[]{Integer.MIN_VALUE,Integer.MAX_VALUE,Integer.MIN_VALUE},3,1,1);
        Random r=new Random(122202);
        for(int t=0;t<500;t++){
            int[] a=new int[r.nextInt(35)];
            for(int i=0;i<a.length;i++)a[i]=r.nextInt(9)-4;
            int w=1+r.nextInt(40),k=r.nextInt(8);
            check(a,w,k,oracle(a,w,k));
        }
        int[] a=new int[200000];Arrays.fill(a,7);
        check(a,100000,1,100001);
        for(int i=0;i<a.length;i++)a[i]=i;
        check(a,100000,0,100001);
        System.out.println("Passed "+checks+" checks");
    }
}
