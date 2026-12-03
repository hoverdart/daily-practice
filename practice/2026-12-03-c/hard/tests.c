#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include "solution.c"
static unsigned seed=20261203u;
static unsigned rnd(void){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;}
static void enumerate(const Edge*e,int m,int v,int t,int left,long long cost,long long *best){
    if(v==t && cost<*best) *best=cost;
    if(!left) return;
    for(int i=0;i<m;i++) if(e[i].from==v)
        enumerate(e,m,e[i].to,t,left-1,cost+e[i].cost,best);
}
static void check(int n,const Edge*e,int m,int s,int t,int H){
    long long best=LLONG_MAX, got=987654321;
    enumerate(e,m,s,t,H,0,&best);
    int status=cheapest_bounded(n,e,m,s,t,H,&got);
    assert(status==(best!=LLONG_MAX));
    assert(got==(status?best:987654321));
}
int main(void){
    Edge a[]={{0,1,4},{1,2,-10},{0,2,1}}, b[]={{0,0,-3},{0,1,5}}, c[]={{0,0,-4}};
    check(3,a,3,0,2,1); check(3,a,3,0,2,2);
    check(3,a,3,0,2,0); check(2,b,2,0,1,3);
    check(2,NULL,0,0,1,10); check(1,c,1,0,0,2);
    check(1,NULL,0,0,0,0);
    Edge d[]={{0,1,8},{0,1,-1},{1,0,0},{1,1,-2}};
    check(2,d,4,0,1,5);
    for(int z=0;z<2000;z++){
        int n=1+(int)(rnd()%5),m=(int)(rnd()%11),H=(int)(rnd()%6);
        Edge e[10];
        for(int j=0;j<m;j++){
            e[j].from=(int)(rnd()%(unsigned)n);
            e[j].to=(int)(rnd()%(unsigned)n);
            e[j].cost=(int)(rnd()%21)-10;
        }
        check(n,e,m,(int)(rnd()%(unsigned)n),(int)(rnd()%(unsigned)n),H);
    }
    Edge loop={0,0,-1000000000}; long long out=0;
    assert(cheapest_bounded(1,&loop,1,0,0,100,&out)==1 && out==-100000000000LL);
    Edge *e=malloc(10000*sizeof *e); assert(e);
    for(int i=0;i<10000;i++) e[i]=(Edge){i%1999,i%1999+1,1000000000};
    assert(cheapest_bounded(2000,e,10000,0,100,100,&out)==1 && out==100000000000LL);
    out=123;
    assert(cheapest_bounded(2000,e,10000,0,101,100,&out)==0 && out==123);
    free(e); puts("hard: passed 2000 randomized, 8 fixed, 3 stress cases");
    return 0;
}

