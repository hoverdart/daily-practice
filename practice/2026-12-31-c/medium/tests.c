#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "solution.c"
static unsigned rng=73;
static unsigned rnd(void){rng=rng*1664525u+1013904223u;return rng;}
static int brute(const int *a,int n,int k){
    if(!k)return 0;
    int best=n+1;
    for(int l=0;l<n;++l){
        int distinct=0;
        for(int r=l;r<n;++r){
            int seen=0;
            for(int i=l;i<r;++i)if(a[i]==a[r]){seen=1;break;}
            distinct+=!seen;
            if(distinct>=k){if(r-l+1<best)best=r-l+1;break;}
        }
    }
    return best==n+1?-1:best;
}
static void check(const int *a,int n,int k){assert(shortest_span(a,n,k)==brute(a,n,k));}
int main(void){
    check(NULL,0,0);check(NULL,0,1);check((int[]){1,1,2,3,1},5,3);
    check((int[]){65535,0,65535},3,2);check((int[]){8,8,8},3,2);
    check((int[]){1,2,3},3,0);check((int[]){3,3,4,4,5},5,3);
    int a[32];
    for(int t=0;t<500;++t){int n=(int)(rnd()%33),k=(int)(rnd()%10);for(int i=0;i<n;++i)a[i]=(int)(rnd()%7);check(a,n,k);}
    int *big=malloc(200000*sizeof *big);assert(big);
    for(int i=0;i<200000;++i)big[i]=i%65536;
    assert(shortest_span(big,200000,65536)==65536);
    assert(shortest_span(big,200000,65537)==-1);
    free(big);puts("medium: 509 cases passed");
}
