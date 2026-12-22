import java.util.*;
public class Solution {
    public static long[] bestRoute(int n,int[][] edges,int source,int target){
        List<List<int[]>> graph=new ArrayList<>();
        for(int i=0;i<n;i++)graph.add(new ArrayList<>());
        for(int[] e:edges)graph.get(e[0]).add(new int[]{e[1],e[2]});
        long[] dist=new long[n], hops=new long[n];
        Arrays.fill(dist,Long.MAX_VALUE);Arrays.fill(hops,Long.MAX_VALUE);
        PriorityQueue<long[]> pq=new PriorityQueue<>(
            Comparator.<long[]>comparingLong(x->x[0]).thenComparingLong(x->x[1]));
        dist[source]=0;hops[source]=0;pq.offer(new long[]{0,0,source});
        while(!pq.isEmpty()){
            long[] cur=pq.poll();int u=(int)cur[2];
            if(cur[0]!=dist[u]||cur[1]!=hops[u])continue;
            if(u==target)return new long[]{cur[0],cur[1]};
            for(int[] e:graph.get(u)){
                int v=e[0];long nd=cur[0]+e[1],nh=cur[1]+1;
                if(nd<dist[v]||(nd==dist[v]&&nh<hops[v])){
                    dist[v]=nd;hops[v]=nh;pq.offer(new long[]{nd,nh,v});
                }
            }
        }
        return new long[]{-1,-1};
    }
}
