#include <limits.h>
#include <stdlib.h>
typedef struct {int from,to,cost;} Link;
int min_reconfigs(int n,const Link *edges,int m,int s,int t){
    if(s==t) return 0;
    int *head=malloc((size_t)n*sizeof *head),*dist=malloc((size_t)n*sizeof *dist);
    int *next=malloc((size_t)(m?m:1)*sizeof *next),cap=m+2;
    int *q=malloc((size_t)cap*sizeof *q);unsigned char *done=calloc((size_t)n,sizeof *done);
    int ans=-2;
    if(!head||!dist||!next||!q||!done) goto cleanup;
    for(int i=0;i<n;i++){head[i]=-1;dist[i]=INT_MAX;}
    for(int i=0;i<m;i++){next[i]=head[edges[i].from];head[edges[i].from]=i;}
    int front=0,back=1;q[0]=s;dist[s]=0;ans=-1;
    while(front!=back){
        int u=q[front];front=(front+1)%cap;
        if(done[u]) continue;
        done[u]=1;
        if(u==t){ans=dist[u];break;}
        for(int e=head[u];e!=-1;e=next[e]){
            int v=edges[e].to,w=edges[e].cost,nd=dist[u]+w;
            if(nd>=dist[v]) continue;
            dist[v]=nd;
            if(w==0){front=(front+cap-1)%cap;q[front]=v;}
            else{q[back]=v;back=(back+1)%cap;}
        }
    }
cleanup:
    free(head);free(dist);free(next);free(q);free(done);return ans;
}
