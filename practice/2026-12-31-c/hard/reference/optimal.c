#include <stdlib.h>
typedef struct { int from, to, restricted; } Edge;
int shortest_route(int n, const Edge *edges, int m, int source, int target) {
    int *head=malloc((size_t)n*sizeof *head);
    int *next=malloc((size_t)(m?m:1)*sizeof *next);
    int *dist=malloc((size_t)2*n*sizeof *dist);
    int *queue=malloc((size_t)2*n*sizeof *queue);
    if(!head||!next||!dist||!queue)abort();
    for(int i=0;i<n;++i)head[i]=-1;
    for(int i=0;i<m;++i){next[i]=head[edges[i].from];head[edges[i].from]=i;}
    for(int i=0;i<2*n;++i)dist[i]=-1;
    int read=0,write=0,answer=-1;
    queue[write++]=2*source;dist[2*source]=0;
    while(read<write){
        int state=queue[read++],v=state/2,used=state%2;
        if(v==target){answer=dist[state];break;}
        for(int e=head[v];e!=-1;e=next[e]){
            int now=used+edges[e].restricted;
            if(now>1)continue;
            int s=2*edges[e].to+now;
            if(dist[s]!=-1)continue;
            dist[s]=dist[state]+1;queue[write++]=s;
        }
    }
    free(queue);free(dist);free(next);free(head);return answer;
}
