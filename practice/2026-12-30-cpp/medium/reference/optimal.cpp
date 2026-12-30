#include <algorithm>
#include <unordered_map>
#include <vector>

int longestHandoff(const std::vector<int>& ids, int k) {
    std::unordered_map<int,int> freq;
    int left=0, excess=0, best=0;
    for (int right=0;right<static_cast<int>(ids.size());++right) {
        if (freq[ids[right]]++>0) ++excess;
        while (excess>k) {
            auto it=freq.find(ids[left++]);
            if (it->second>1) --excess;
            if (--it->second==0) freq.erase(it);
        }
        best=std::max(best,right-left+1);
    }
    return best;
}
