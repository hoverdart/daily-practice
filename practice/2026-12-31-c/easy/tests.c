#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "solution.c"
static unsigned rng = 47;
static unsigned rnd(void) { rng = rng * 1664525u + 1013904223u; return rng; }
static void check(const int *a, size_t n) {
    Node *nodes = malloc((n ? n : 1) * sizeof *nodes);
    assert(nodes);
    for (size_t i = 0; i < n; ++i) nodes[i] = (Node){a[i], i+1<n ? &nodes[i+1] : NULL};
    Node *p = compact_runs(n ? nodes : NULL);
    for (size_t i = 0; i < n; ++i) {
        if (i+1 == n || a[i] != a[i+1]) { assert(p == &nodes[i]); assert(p->id == a[i]); p = p->next; }
    }
    assert(p == NULL);
    free(nodes);
}
int main(void) {
    check(NULL,0); check((int[]){7},1); check((int[]){1,1,2,2,1},5);
    check((int[]){-4,-4,-4},3); check((int[]){1,2,3,4},4);
    int a[80];
    for (int t=0;t<400;++t) { size_t n=rnd()%81; for(size_t i=0;i<n;++i) a[i]=(int)(rnd()%7)-3; check(a,n); }
    int *big=malloc(200000*sizeof *big); assert(big);
    for(int i=0;i<200000;++i) big[i]=i/3;
    check(big,200000); free(big);
    puts("easy: 406 cases passed");
}
