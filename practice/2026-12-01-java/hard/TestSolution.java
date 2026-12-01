import java.util.Arrays;
import java.util.Random;

public class TestSolution {
    static int checks;
    static int oracle(int n, int[][] edges, int s, int t, int H) {
        int inf = Integer.MAX_VALUE;
        int[] prev = new int[n];
        Arrays.fill(prev,inf); prev[s] = 0;
        for (int step = 0; step < Math.min(H,n-1); step++) {
            int[] curr = prev.clone();
            for (int[] e : edges)
                if (prev[e[0]] != inf)
                    curr[e[1]] = Math.min(curr[e[1]],Math.max(prev[e[0]],e[2]));
            prev = curr;
        }
        return prev[t] == inf ? -1 : prev[t];
    }
    static void check(int n, int[][] edges, int s, int t, int h, int expected) {
        int[][] copy = new int[edges.length][];
        for (int i=0;i<edges.length;i++) copy[i]=edges[i].clone();
        int got = Solution.minRating(n,edges,s,t,h);
        if (got != expected || !Arrays.deepEquals(edges,copy))
            throw new AssertionError("n="+n+" H="+h+" expected="+expected+" got="+got);
        checks++;
    }
    public static void main(String[] args) {
        int[][] e = {{0,1,3},{1,2,3},{2,3,3},{0,3,9}};
        check(4,e,0,3,2,9); check(4,e,0,3,3,3); check(4,e,0,3,0,-1);
        check(4,e,2,2,0,0); check(4,e,3,0,100,-1);
        check(2,new int[][]{{0,1,0}},0,1,1,0);
        check(2,new int[][]{{0,1,1000000000},{0,1,7},{0,0,0}},0,1,1,7);
        check(2,new int[][]{{0,1,1000000000}},0,1,1,1000000000);
        check(2,new int[][]{},0,1,1,-1);
        Random rng = new Random(20261203L);
        for (int z=0;z<2000;z++) {
            int n=1+rng.nextInt(10);
            int[][] edges=new int[rng.nextInt(45)][3];
            for(int[] a:edges) {a[0]=rng.nextInt(n); a[1]=rng.nextInt(n); a[2]=rng.nextInt(31);}
            int s=rng.nextInt(n),t=rng.nextInt(n),h=rng.nextInt(15);
            check(n,edges,s,t,h,oracle(n,edges,s,t,h));
        }
        int n=100000;
        int[][] chain=new int[n-1][3];
        for(int i=0;i<n-1;i++) {chain[i][0]=i;chain[i][1]=i+1;chain[i][2]=i+1;}
        check(n,chain,0,n-1,1000000000,n-1);
        check(n,chain,0,n-1,n-2,-1);
        System.out.println("PASS hard: " + checks + " checks");
    }
}
