#include <stddef.h>
#include <stdlib.h>
int shortest_span(const int *ids, int n, int k) {
    if (k == 0) return 0;
    if (k > n || k > 65536) return -1;
    int *freq = calloc(65536, sizeof *freq);
    if (!freq) abort();
    int left = 0, distinct = 0, best = n+1;
    for (int right = 0; right < n; ++right) {
        if (freq[ids[right]]++ == 0) ++distinct;
        while (distinct >= k) {
            int len = right-left+1;
            if (len < best) best = len;
            if (--freq[ids[left++]] == 0) --distinct;
        }
    }
    free(freq);
    return best == n+1 ? -1 : best;
}
