#include <algorithm>
#include <array>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

std::vector<long long> leastCongestion(int n,
    const std::vector<std::array<int,3>>& edges, int s) {
    std::vector<std::vector<std::pair<int,int>>> adj(n);
    for (auto [u,v,w]:edges) adj[u].emplace_back(v,w);
    const long long inf=std::numeric_limits<long long>::max();
    std::vector<long long> best(n,inf);
    using Entry=std::pair<long long,int>;
    std::priority_queue<Entry,std::vector<Entry>,std::greater<Entry>> pq;
    best[s]=0;
    pq.emplace(0,s);
    while (!pq.empty()) {
        auto [cost,u]=pq.top();
        pq.pop();
        if (cost!=best[u]) continue;
        for (auto [v,w]:adj[u]) {
            long long candidate=std::max(cost,static_cast<long long>(w));
            if (candidate<best[v]) {
                best[v]=candidate;
                pq.emplace(candidate,v);
            }
        }
    }
    for (auto& x:best) if (x==inf) x=-1;
    return best;
}
