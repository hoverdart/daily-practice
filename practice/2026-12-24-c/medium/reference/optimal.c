#include <stdlib.h>
int longest_stable(const int *a,int n,int U,int k){
    if(n==0) return 0;
    int *freq=calloc((size_t)U,sizeof *freq);if(!freq) return -1;
    int left=0,heavy=0,best=0;
    for(int right=0;right<n;right++){
        if(++freq[a[right]]==3) ++heavy;
        while(heavy>k){if(freq[a[left++]]--==3) --heavy;}
        int len=right-left+1;if(len>best) best=len;
    }
    free(freq);return best;
}
