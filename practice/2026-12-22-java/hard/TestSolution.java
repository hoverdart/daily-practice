import java.util.*;
public class TestSolution {
    static int checks;
    static long[] oracle(int n,int[][] edges,int s,int t){
        long inf=Long.MAX_VALUE/4;
        long[] d=new long[n],h=new long[n];Arrays.fill(d,inf);Arrays.fill(h,inf);
        d[s]=0;h[s]=0;
        for(int i=1;i<n;i++){
            long[] nd=d.clone(),nh=h.clone();
            for(int[] e:edges){
                int u=e[0],v=e[1];if(d[u]==inf)continue;
                long a=d[u]+e[2],b=h[u]+1;
                if(a<nd[v]||(a==nd[v]&&b<nh[v])){nd[v]=a;nh[v]=b;}
            }
            d=nd;h=nh;
        }
        return d[t]==inf?new long[]{-1,-1}:new long[]{d[t],h[t]};
    }
    static void check(int n,int[][] e,int s,int t,long[] expected){
        int[][] copy=Arrays.stream(e).map(int[]::clone).toArray(int[][]::new);
        long[] actual=Solution.bestRoute(n,e,s,t);
        if(!Arrays.equals(actual,expected)||!Arrays.deepEquals(e,copy))
            throw new AssertionError("expected "+Arrays.toString(expected)+" got "+Arrays.toString(actual));
        checks++;
    }
    public static void main(String[] args){
        check(4,new int[][]{{0,1,2},{1,3,3},{0,3,5},{0,2,1},{2,3,5}},0,3,new long[]{5,1});
        check(3,new int[][]{{0,1,0},{1,0,0},{1,2,0},{0,2,0}},0,2,new long[]{0,1});
        check(3,new int[][]{{0,1,1}},0,2,new long[]{-1,-1});
        check(1,new int[][]{{0,0,0}},0,0,new long[]{0,0});
        check(4,new int[][]{{0,1,1000000000},{1,2,1000000000},{2,3,1000000000}},0,3,new long[]{3000000000L,3});
        check(4,new int[][]{{0,1,8},{0,1,1},{1,2,1},{2,3,1},{0,3,4}},0,3,new long[]{3,3});
        check(5,new int[][]{{0,1,0},{1,2,0},{2,3,5},{0,4,5},{4,3,0}},0,3,new long[]{5,2});
        Random r=new Random(122203);
        for(int i=0;i<400;i++){
            int n=1+r.nextInt(9);int[][] e=new int[r.nextInt(35)][3];
            for(int[] x:e){x[0]=r.nextInt(n);x[1]=r.nextInt(n);x[2]=r.nextInt(8);}
            int s=r.nextInt(n),t=r.nextInt(n);check(n,e,s,t,oracle(n,e,s,t));
        }
        int n=100000;int[][] e=new int[n-1][3];
        for(int i=0;i<n-1;i++)e[i]=new int[]{i,i+1,1000000000};
        check(n,e,0,n-1,new long[]{(n-1)*1000000000L,n-1});
        System.out.println("Passed "+checks+" checks");
    }
}
