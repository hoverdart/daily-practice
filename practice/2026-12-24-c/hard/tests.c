#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "solution.c"
static uint32_t seed=20261226u;
static uint32_t rnd(void){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;}
static int brute(int n,const Link *e,int m,int s,int t){
    int d[12];for(int i=0;i<n;i++) d[i]=1000000;d[s]=0;
    for(int i=1;i<n;i++) for(int j=0;j<m;j++) if(d[e[j].from]+e[j].cost<d[e[j].to]) d[e[j].to]=d[e[j].from]+e[j].cost;
    return d[t]==1000000?-1:d[t];
}
static void check(int n,const Link *e,int m,int s,int t){assert(min_reconfigs(n,e,m,s,t)==brute(n,e,m,s,t));}
int main(void){
    Link a[]={{0,1,1},{0,2,0},{2,1,0},{1,3,1},{2,2,0}},b[]={{0,1,1},{0,1,0},{1,0,0}};
    check(4,a,5,0,3);check(4,a,5,0,1);check(4,a,5,3,0);check(4,a,5,2,2);check(2,b,3,0,1);check(2,b,3,1,0);check(2,NULL,0,0,1);check(1,NULL,0,0,0);
    for(int z=0;z<400;z++){
        int n=1+(int)(rnd()%12),m=(int)(rnd()%81);Link e[80];
        for(int i=0;i<m;i++){e[i].from=(int)(rnd()%(uint32_t)n);e[i].to=(int)(rnd()%(uint32_t)n);e[i].cost=(int)(rnd()%2);}
        int s=(int)(rnd()%(uint32_t)n),t=(int)(rnd()%(uint32_t)n);check(n,e,m,s,t);
    }
    int n=100000,m=2*(n-1);Link *e=malloc((size_t)m*sizeof *e);assert(e);
    for(int i=0;i<n-1;i++){e[2*i]=(Link){i,i+1,1};e[2*i+1]=(Link){i,i+1,0};}
    assert(min_reconfigs(n,e,m,0,n-1)==0);
    for(int i=0;i<m;i++) e[i].cost=1;
    assert(min_reconfigs(n,e,m,0,n-1)==n-1);free(e);
    puts("hard: 400 randomized, 8 fixed, 2 stress passed");return 0;
}
