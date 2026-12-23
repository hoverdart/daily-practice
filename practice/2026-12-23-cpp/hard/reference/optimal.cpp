#include <functional>
#include <limits>
#include <queue>
#include <tuple>
#include <utility>
#include <vector>

std::pair<long long,int> cheapestAlternatives(int n,
    const std::vector<std::tuple<int,int,int>>& links,int s,int t) {
    constexpr int mod=1000000007;
    constexpr long long inf=std::numeric_limits<long long>::max()/4;
    std::vector<std::vector<std::pair<int,int>>> adj(n);
    for(auto [u,v,w]:links) adj[u].emplace_back(v,w);
    std::vector<long long> dist(n,inf);
    std::vector<int> ways(n,0);
    using Entry=std::pair<long long,int>;
    std::priority_queue<Entry,std::vector<Entry>,std::greater<Entry>> pq;
    dist[s]=0; ways[s]=1; pq.emplace(0,s);
    while(!pq.empty()) {
        auto [d,u]=pq.top(); pq.pop();
        if(d!=dist[u]) continue;
        if(u==t) return {d,ways[u]};
        for(auto [v,w]:adj[u]) {
            long long nd=d+w;
            if(nd<dist[v]) {
                dist[v]=nd; ways[v]=ways[u];
                pq.emplace(nd,v);
            } else if(nd==dist[v]) {
                ways[v]=(ways[v]+ways[u])%mod;
            }
        }
    }
    return {-1,0};
}
