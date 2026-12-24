#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "solution.c"
static uint32_t seed=20261225u;
static uint32_t rnd(void){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;}
static int brute(const int *a,int n,int U,int k){
    int best=0;
    for(int l=0;l<n;l++) for(int r=l;r<n;r++){
        int heavy=0;
        for(int id=0;id<U;id++){int count=0;for(int i=l;i<=r;i++) count+=(a[i]==id);heavy+=(count>=3);}
        if(heavy<=k&&r-l+1>best) best=r-l+1;
    }
    return best;
}
static void check(const int *a,int n,int U,int k){assert(longest_stable(a,n,U,k)==brute(a,n,U,k));}
int main(void){
    int a[]={1,1,1,2,2,2},b[]={0,0,0,0,0},c[]={0,1,0,1,0,1,0};
    check(a,6,3,1);check(a,6,3,0);check(a,6,3,2);check(b,5,1,0);check(b,5,1,1);check(c,7,2,0);check(c,7,2,1);check(NULL,0,1,0);
    for(int t=0;t<500;t++){
        int x[24],n=(int)(rnd()%25),U=1+(int)(rnd()%7),k=(int)(rnd()%(uint32_t)(U+1));
        for(int i=0;i<n;i++) x[i]=(int)(rnd()%(uint32_t)U);
        check(x,n,U,k);
    }
    int n=200000;int *x=calloc((size_t)n,sizeof *x);assert(x);
    assert(longest_stable(x,n,1,0)==2);assert(longest_stable(x,n,1,1)==n);
    for(int i=0;i<n;i++) x[i]=i;
    assert(longest_stable(x,n,n,0)==n);free(x);
    puts("medium: 500 randomized, 8 fixed, 3 stress passed");return 0;
}
