import java.util.*;
public class Solution {
    public static long[] escalationCosts(int n, int[][] edges, int source) {
        List<List<int[]>> adj = new ArrayList<>(n);
        for (int i = 0; i < n; i++) adj.add(new ArrayList<>());
        int[] indegree = new int[n];
        for (int[] e : edges) { adj.get(e[0]).add(e); indegree[e[1]]++; }
        long inf = Long.MAX_VALUE;
        long[] dist = new long[n]; Arrays.fill(dist,inf); dist[source] = 0;
        ArrayDeque<Integer> queue = new ArrayDeque<>();
        for (int v = 0; v < n; v++) if (indegree[v] == 0) queue.addLast(v);
        while (!queue.isEmpty()) {
            int u = queue.removeFirst();
            for (int[] e : adj.get(u)) {
                int v = e[1];
                if (dist[u] != inf) dist[v] = Math.min(dist[v],dist[u]+e[2]);
                if (--indegree[v] == 0) queue.addLast(v);
            }
        }
        return dist;
    }
}
