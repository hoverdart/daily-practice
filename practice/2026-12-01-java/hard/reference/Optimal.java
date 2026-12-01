import java.util.Arrays;

public class Solution {
    public static int minRating(int n, int[][] edges, int s, int t, int H) {
        if (s == t) return 0;
        if (H == 0) return -1;
        int m = edges.length, max = 0;
        int[] head = new int[n], next = new int[m], to = new int[m], w = new int[m];
        Arrays.fill(head, -1);
        for (int i = 0; i < m; i++) {
            int[] e = edges[i];
            to[i] = e[1]; w[i] = e[2]; max = Math.max(max, w[i]);
            next[i] = head[e[0]]; head[e[0]] = i;
        }
        int[] dist = new int[n], queue = new int[n];
        int limit = Math.min(H,n-1);
        if (!feasible(s,t,limit,max,head,next,to,w,dist,queue)) return -1;
        int lo = 0, hi = max;
        while (lo < hi) {
            int mid = lo + (hi-lo)/2;
            if (feasible(s,t,limit,mid,head,next,to,w,dist,queue)) hi = mid;
            else lo = mid + 1;
        }
        return lo;
    }
    private static boolean feasible(int s, int t, int H, int cap,
            int[] head, int[] next, int[] to, int[] w, int[] dist, int[] queue) {
        Arrays.fill(dist,-1);
        int l = 0, r = 0;
        dist[s] = 0; queue[r++] = s;
        while (l < r) {
            int u = queue[l++];
            if (dist[u] == H) continue;
            for (int i = head[u]; i != -1; i = next[i]) {
                int v = to[i];
                if (w[i] > cap || dist[v] != -1) continue;
                dist[v] = dist[u]+1;
                if (v == t) return true;
                queue[r++] = v;
            }
        }
        return false;
    }
}
