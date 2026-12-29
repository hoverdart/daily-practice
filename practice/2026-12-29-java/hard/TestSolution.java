import java.util.*;
public class TestSolution {
    static int checks;
    static final long X = Long.MAX_VALUE;
    static long[] oracle(int n, int[][] edges, int source) {
        long[] d = new long[n]; Arrays.fill(d,X); d[source] = 0;
        for (int i = 1; i < n; i++) {
            long[] next = d.clone();
            for (int[] e : edges) if (d[e[0]] != X) next[e[1]] = Math.min(next[e[1]],d[e[0]]+e[2]);
            d = next;
        }
        return d;
    }
    static void check(int n, int[][] edges, int source, long[] want) {
        int[][] original = Arrays.stream(edges).map(int[]::clone).toArray(int[][]::new);
        long[] got = Solution.escalationCosts(n,edges,source);
        if (!Arrays.equals(got,want) || !Arrays.deepEquals(edges,original)) throw new AssertionError("wrong distances");
        checks++;
    }
    public static void main(String[] args) {
        check(5,new int[][]{{0,1,2},{0,2,7},{2,1,-9},{1,3,4}},0,new long[]{0,-2,7,2,X});
        check(1,new int[][]{},0,new long[]{0});
        check(3,new int[][]{{2,1,-5}},1,new long[]{X,0,X});
        check(3,new int[][]{{0,1,4},{0,1,-1},{1,2,0}},0,new long[]{0,-1,-1});
        check(4,new int[][]{{0,1,1000000000},{1,2,1000000000},{2,3,1000000000}},0,new long[]{0,1000000000L,2000000000L,3000000000L});
        Random r = new Random(293);
        for (int t = 0; t < 400; t++) {
            int n = 1+r.nextInt(14); List<Integer> order = new ArrayList<>();
            for (int i = 0; i < n; i++) order.add(i); Collections.shuffle(order,r);
            List<int[]> list = new ArrayList<>();
            for (int i = 0; i < n; i++) for (int j = i+1; j < n; j++) if (r.nextInt(4)==0) {
                list.add(new int[]{order.get(i),order.get(j),r.nextInt(31)-15});
                if (r.nextInt(5)==0) list.add(new int[]{order.get(i),order.get(j),r.nextInt(31)-15});
            }
            Collections.shuffle(list,r); int[][] edges = list.toArray(new int[0][]); int s = r.nextInt(n);
            check(n,edges,s,oracle(n,edges,s));
        }
        int n = 100000; int[][] edges = new int[n-1][3]; long[] expected = new long[n];
        for (int i = 0; i < n-1; i++) { edges[i] = new int[]{n-1-i,n-2-i,-1000000000}; expected[n-2-i] = -(i+1L)*1000000000; }
        check(n,edges,n-1,expected);
        System.out.println("Passed " + checks + " checks");
    }
}
