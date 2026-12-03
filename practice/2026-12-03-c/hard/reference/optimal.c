#include <stdlib.h>
#include <string.h>
#include <limits.h>
typedef struct { int from,to,cost; } Edge;
int cheapest_bounded(int n,const Edge *edges,int m,int s,int t,int H,long long *out){
    const long long INF=LLONG_MAX/4;
    size_t bytes=(size_t)n*sizeof(long long);
    long long *prev=malloc(bytes), *next=malloc(bytes);
    if(!prev || !next){free(prev);free(next);return -1;}
    for(int v=0;v<n;v++) prev[v]=INF;
    prev[s]=0;
    for(int h=0;h<H;h++){
        memcpy(next,prev,bytes);
        int changed=0;
        for(int j=0;j<m;j++){
            Edge e=edges[j];
            if(prev[e.from]==INF) continue;
            long long cand=prev[e.from]+(long long)e.cost;
            if(cand<next[e.to]){next[e.to]=cand;changed=1;}
        }
        long long *tmp=prev;prev=next;next=tmp;
        if(!changed) break;
    }
    int found=prev[t]!=INF;
    if(found) *out=prev[t];
    free(prev);free(next);
    return found;
}

