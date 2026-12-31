#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "solution.c"
static unsigned rng=91;
static unsigned rnd(void){rng=rng*1664525u+1013904223u;return rng;}
static int brute(int n,const Edge *e,int m,int source,int target){
    int d[24];for(int i=0;i<2*n;++i)d[i]=1000000;d[2*source]=0;
    for(int pass=0;pass<2*n-1;++pass){
        for(int i=0;i<m;++i)for(int used=0;used+e[i].restricted<=1;++used){
            int u=2*e[i].from+used,v=2*e[i].to+used+e[i].restricted;
            if(d[u]+1<d[v])d[v]=d[u]+1;
        }
    }
    int a=d[2*target],b=d[2*target+1],best=a<b?a:b;return best==1000000?-1:best;
}
static void check(int n,const Edge *e,int m,int s,int t){assert(shortest_route(n,e,m,s,t)==brute(n,e,m,s,t));}
int main(void){
    check(1,NULL,0,0,0);check(2,NULL,0,0,1);
    check(3,(Edge[]){{0,1,1},{1,2,1}},2,0,2);
    check(4,(Edge[]){{0,2,1},{0,1,0},{1,2,0},{2,3,1}},4,0,3);
    check(3,(Edge[]){{0,1,1},{0,1,0},{1,0,0},{1,2,1},{2,2,0}},5,0,2);
    check(2,(Edge[]){{0,1,1}},1,0,1);
    Edge e[60];
    for(int t=0;t<400;++t){int n=1+(int)(rnd()%12),m=(int)(rnd()%61);for(int i=0;i<m;++i){e[i].from=(int)(rnd()%n);e[i].to=(int)(rnd()%n);e[i].restricted=(int)((rnd()>>16)%2);}int s=(int)(rnd()%n),z=(int)(rnd()%n);check(n,e,m,s,z);}
    Edge *big=malloc(99999*sizeof *big);assert(big);
    for(int i=0;i<99999;++i)big[i]=(Edge){i,i+1,i==50000};
    assert(shortest_route(100000,big,99999,0,99999)==99999);
    big[20].restricted=1;assert(shortest_route(100000,big,99999,0,99999)==-1);
    free(big);puts("hard: 408 cases passed");
}
