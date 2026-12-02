#include <algorithm>
#include <deque>
#include <vector>

int shortestRecovery(const std::vector<int>& gains, long long target) {
    const int n=static_cast<int>(gains.size());
    std::vector<long long> prefix(n+1,0);
    for(int i=0;i<n;++i) prefix[i+1]=prefix[i]+gains[i];
    std::deque<int> candidates;
    int best=n+1;
    for(int r=0;r<=n;++r) {
        while(!candidates.empty() && prefix[r]-prefix[candidates.front()]>=target) {
            best=std::min(best,r-candidates.front());
            candidates.pop_front();
        }
        while(!candidates.empty() && prefix[candidates.back()]>=prefix[r])
            candidates.pop_back();
        candidates.push_back(r);
    }
    return best==n+1 ? -1 : best;
}
