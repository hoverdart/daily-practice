static void reverse_range(int *a, int lo, int hi) {
    while (lo < hi) {
        int t=a[lo]; a[lo++]=a[hi]; a[hi--]=t;
    }
}
void rotate_queue(int *a, int n, long long k) {
    if (n < 2) return;
    int d=(int)(k%n);
    if (!d) return;
    reverse_range(a,0,d-1);
    reverse_range(a,d,n-1);
    reverse_range(a,0,n-1);
}

