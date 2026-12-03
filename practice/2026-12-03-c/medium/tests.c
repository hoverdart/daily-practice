#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "solution.c"
static unsigned seed=20261203u;
static unsigned rnd(void){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;}
static long long oracle(const int*a,int n,int U,const int*req,int q,int L){
    int cnt[12]; assert(U<=12);
    long long ans=0;
    for(int l=0;l<n;l++){
        for(int j=0;j<U;j++) cnt[j]=0;
        for(int r=l;r<n && r-l+1<=L;r++){
            cnt[a[r]]++;
            int good=1;
            for(int j=0;j<q;j++) if(cnt[req[j]]<2) good=0;
            ans+=good;
        }
    }
    return ans;
}
static void check(const int*a,int n,int U,const int*r,int q,int L){
    assert(count_verified(a,n,U,r,q,L)==oracle(a,n,U,r,q,L));
}
int main(void){
    int a[]={1,2,1,2,1}, b[]={1,1,1,1}, c[]={0,1,0}, r[]={1,2};
    assert(count_verified(a,5,3,r,2,4)==2);
    assert(count_verified(b,4,3,r,1,3)==5);
    assert(count_verified(c,3,3,r,1,3)==0);
    check(NULL,0,3,r,1,0); check(a,5,3,r,2,0);
    check(a,5,3,r,2,5); check(a,5,3,r,1,1);
    for(int t=0;t<1800;t++){
        int U=1+(int)(rnd()%10), n=(int)(rnd()%31), q=1+(int)(rnd()%(unsigned)U);
        int x[30], req[10], ids[10];
        for(int i=0;i<U;i++) ids[i]=i;
        for(int i=0;i<q;i++){
            int j=i+(int)(rnd()%(unsigned)(U-i)),tmp=ids[i];
            ids[i]=ids[j]; ids[j]=tmp; req[i]=ids[i];
        }
        for(int i=0;i<n;i++) x[i]=(int)(rnd()%(unsigned)U);
        check(x,n,U,req,q,(int)(rnd()%(unsigned)(n+1)));
    }
    int n=200000, req=0; int*x=calloc((size_t)n,sizeof *x); assert(x);
    assert(count_verified(x,n,200000,&req,1,3)==2LL*n-3);
    assert(count_verified(x,n,200000,&req,1,n)==(long long)n*(n-1)/2);
    free(x); puts("medium: passed 1800 randomized, 7 fixed, 2 stress cases");
    return 0;
}

