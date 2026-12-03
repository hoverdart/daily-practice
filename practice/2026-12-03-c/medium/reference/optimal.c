#include <stdlib.h>
long long count_verified(const int *a,int n,int U,
                         const int *required,int q,int L){
    if (L<2 || n<2) return 0;
    int *cnt=calloc((size_t)U,sizeof *cnt);
    if (!cnt) return -1;
    /* -1 = irrelevant; nonnegative = current frequency of a required ID. */
    for(int i=0;i<U;i++) cnt[i]=-1;
    for(int i=0;i<q;i++) cnt[required[i]]=0;
    int left=0, missing=q;
    long long ans=0;
    for(int right=0;right<n;right++){
        int x=a[right];
        if(cnt[x]>=0 && ++cnt[x]==2) --missing;
        while(missing==0){
            int y=a[left++];
            if(cnt[y]>=0 && cnt[y]--==2) ++missing;
        }
        int low=right-L+1;
        if(low<0) low=0;
        if(left>low) ans+=(long long)left-low;
    }
    free(cnt);
    return ans;
}

