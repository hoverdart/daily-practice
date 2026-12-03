#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include "solution.c"
static unsigned seed=20261203u;
static unsigned rnd(void){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;}
static void check(const int *a,int n,long long k){
    int b[64];
    for(int i=0;i<n;i++) b[i]=a[i];
    rotate_queue(n?b:NULL,n,k);
    for(int i=0;i<n;i++) assert(b[i]==a[(i+k%n)%n]);
}
int main(void){
    int a[]={8,3,3,9,2}, b[]={INT_MIN,INT_MAX};
    check(a,5,2); check(a,5,0); check(a,5,1000000000000000000LL);
    check(b,2,1); check(a,1,99); check(NULL,0,10);
    for(int t=0;t<1200;t++){
        int x[64],n=(int)(rnd()%65);
        for(int i=0;i<n;i++) x[i]=(int)(rnd()%21)-10;
        check(x,n,(long long)rnd()*1000001);
    }
    int n=200000; int *x=malloc((size_t)n*sizeof *x); assert(x);
    for(int i=0;i<n;i++) x[i]=i;
    rotate_queue(x,n,123456789012345LL);
    for(int i=0;i<n;i++) assert(x[i]==(i+123456789012345LL%n)%n);
    free(x); puts("easy: passed 1200 randomized, 6 fixed, 1 stress case");
    return 0;
}

