import java.util.*;
public class TestSolution {
    static int checks;
    static final long INF=Long.MAX_VALUE/4;
    // Enumerate simple paths on small graphs, recording the union of minimum paths.
    static class Search {
        long best=INF;
        boolean[] union;
        Search(int m){union=new boolean[m];}
        void visit(int u,int t,int[][] e,boolean[] seen,boolean[] path,boolean[] banned,long cost){
            if(cost>best) return;
            if(u==t){
                if(cost<best){best=cost;Arrays.fill(union,false);}
                for(int i=0;i<path.length;i++) if(path[i]) union[i]=true;
                return;
            }
            seen[u]=true;
            for(int i=0;i<e.length;i++){
                int[] a=e[i];
                if(a[0]!=u || seen[a[1]] || (banned!=null && banned[i])) continue;
                path[i]=true;
                visit(a[1],t,e,seen,path,banned,cost+a[2]);
                path[i]=false;
            }
            seen[u]=false;
        }
    }
    static long oracle(int n,int[][] e,int s,int t){
        Search first=new Search(e.length);
        first.visit(s,t,e,new boolean[n],new boolean[e.length],null,0);
        if(first.best==INF) return -1;
        Search second=new Search(e.length);
        second.visit(s,t,e,new boolean[n],new boolean[e.length],first.union,0);
        return second.best==INF?-1:second.best;
    }
    static void check(int n,int[][] e,int s,int t,long expected){
        int[][] copy=Arrays.stream(e).map(int[]::clone).toArray(int[][]::new);
        long got=Solution.backupCost(n,e,s,t);
        if(got!=expected || !Arrays.deepEquals(e,copy))
            throw new AssertionError("expected="+expected+" got="+got+" n="+n+" s="+s+" t="+t);
        checks++;
    }
    public static void main(String[] args){
        check(4,new int[][]{{0,1,2},{1,3,2},{0,2,2},{2,3,2},{0,3,7}},0,3,7);
        check(3,new int[][]{{0,1,1},{0,1,4},{1,2,1},{0,2,9}},0,2,9);
        check(2,new int[][]{{0,1,1},{0,1,5}},0,1,5);
        check(2,new int[][]{{0,1,1}},0,1,-1);
        check(2,new int[][]{{1,0,1}},0,1,-1);
        check(1,new int[][]{{0,0,1}},0,0,0);
        check(2,new int[][]{{0,1,1},{0,1,1},{0,1,2}},0,1,2);
        check(4,new int[][]{{0,3,1},{0,1,1000000000},{1,2,1000000000},{2,3,1000000000}},0,3,3000000000L);
        check(4,new int[][]{{0,1,1},{1,3,1},{0,2,2},{2,1,2},{2,3,9},{1,0,1}},0,3,11);
        Random rng=new Random(1210);
        for(int z=0;z<700;z++){
            int n=1+rng.nextInt(7),m=rng.nextInt(17);
            int[][] e=new int[m][3];
            for(int i=0;i<m;i++) e[i]=new int[]{rng.nextInt(n),rng.nextInt(n),1+rng.nextInt(9)};
            int s=rng.nextInt(n),t=rng.nextInt(n);
            check(n,e,s,t,oracle(n,e,s,t));
        }
        int n=100000; int[][] e=new int[n][3];
        for(int i=0;i<n-1;i++) e[i]=new int[]{i,i+1,1};
        e[n-1]=new int[]{0,n-1,200000};
        check(n,e,0,n-1,200000);
        System.out.println("Passed "+checks+" checks");
    }
}
