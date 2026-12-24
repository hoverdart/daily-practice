#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "solution.c"
static uint32_t seed=20261224u;
static uint32_t rnd(void){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;}
static int cmp(const void *a,const void *b){int x=*(const int*)a,y=*(const int*)b;return (x>y)-(x<y);}
static int contains(const int *a,int n,int x){for(int i=0;i<n;i++) if(a[i]==x) return 1;return 0;}
static void check(const int *a,int n,const int *b,int m){
    int out[64],want[64],k=0;
    for(int i=0;i<n;i++) if(!contains(b,m,a[i])&&!contains(want,k,a[i])) want[k++]=a[i];
    for(int i=0;i<m;i++) if(!contains(a,n,b[i])&&!contains(want,k,b[i])) want[k++]=b[i];
    qsort(want,(size_t)k,sizeof *want,cmp);
    int got=exclusive_ids(a,n,b,m,out);assert(got==k);
    for(int i=0;i<k;i++) assert(out[i]==want[i]);
}
int main(void){
    int a[]={1,1,3,5,5},b[]={1,2,2,5,9},c[]={INT_MIN,0,INT_MAX},d[]={INT_MIN,INT_MIN,INT_MAX};
    check(a,5,b,5);check(c,3,d,3);check(a,5,NULL,0);check(NULL,0,b,5);check(NULL,0,NULL,0);check(a,5,a,5);
    assert(exclusive_ids(NULL,0,NULL,0,NULL)==0);
    for(int t=0;t<300;t++){
        int x[32],y[32],n=(int)(rnd()%33),m=(int)(rnd()%33);
        for(int i=0;i<n;i++) x[i]=(int)(rnd()%17)-8;
        for(int i=0;i<m;i++) y[i]=(int)(rnd()%17)-8;
        qsort(x,(size_t)n,sizeof *x,cmp);qsort(y,(size_t)m,sizeof *y,cmp);check(x,n,y,m);
    }
    int n=100000;int *x=malloc((size_t)n*sizeof *x),*y=malloc((size_t)n*sizeof *y),*out=malloc((size_t)2*n*sizeof *out);assert(x&&y&&out);
    for(int i=0;i<n;i++){x[i]=2*i;y[i]=2*i+1;}
    assert(exclusive_ids(x,n,y,n,out)==2*n);for(int i=0;i<2*n;i++) assert(out[i]==i);
    free(x);free(y);free(out);puts("easy: 300 randomized, 7 fixed, 1 stress passed");return 0;
}
