#include <unordered_map>
#include <vector>

long long countQuietSpans(const std::vector<int>& ids, long long k) {
    std::unordered_map<int,int> count;
    std::size_t left=0;
    long long pairs=0, answer=0;
    for (std::size_t right=0;right<ids.size();++right) {
        pairs += count[ids[right]]++;
        while (pairs>k) {
            int x=ids[left++];
            auto it=count.find(x);
            pairs -= --it->second;
            if (it->second==0) count.erase(it);
        }
        answer += static_cast<long long>(right+1-left);
    }
    return answer;
}
