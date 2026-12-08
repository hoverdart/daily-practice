import java.util.*;
public class Solution {
    private static final long INF=Long.MAX_VALUE/4;
    private static class Arc {
        final int to,w,id;
        Arc(int to,int w,int id){this.to=to;this.w=w;this.id=id;}
    }
    private static List<List<Arc>> graph(int n,int[][] edges,boolean reverse){
        List<List<Arc>> g=new ArrayList<>(n);
        for(int i=0;i<n;i++) g.add(new ArrayList<>());
        for(int i=0;i<edges.length;i++){
            int[] e=edges[i]; int u=reverse?e[1]:e[0],v=reverse?e[0]:e[1];
            g.get(u).add(new Arc(v,e[2],i));
        }
        return g;
    }
    private static long[] dijkstra(List<List<Arc>> g,int source,boolean[] disabled){
        long[] d=new long[g.size()]; Arrays.fill(d,INF); d[source]=0;
        PriorityQueue<long[]> pq=new PriorityQueue<>(Comparator.comparingLong(x->x[0]));
        pq.add(new long[]{0,source});
        while(!pq.isEmpty()){
            long[] cur=pq.remove(); long dist=cur[0]; int u=(int)cur[1];
            if(dist!=d[u]) continue;
            for(Arc a:g.get(u)){
                if(disabled!=null && disabled[a.id]) continue;
                long nd=dist+a.w;
                if(nd<d[a.to]){d[a.to]=nd;pq.add(new long[]{nd,a.to});}
            }
        }
        return d;
    }
    public static long backupCost(int n,int[][] edges,int s,int t){
        if(s==t) return 0;
        List<List<Arc>> g=graph(n,edges,false);
        long[] ds=dijkstra(g,s,null);
        if(ds[t]==INF) return -1;
        long[] dt=dijkstra(graph(n,edges,true),t,null);
        boolean[] disabled=new boolean[edges.length];
        for(int i=0;i<edges.length;i++){
            int[] e=edges[i];
            if(ds[e[0]]!=INF && dt[e[1]]!=INF &&
               ds[e[0]]+e[2]+dt[e[1]]==ds[t]) disabled[i]=true;
        }
        long ans=dijkstra(g,s,disabled)[t];
        return ans==INF?-1:ans;
    }
}
