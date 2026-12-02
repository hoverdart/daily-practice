#include <array>
#include <functional>
#include <limits>
#include <queue>
#include <tuple>
#include <vector>

struct Link { int from, to, time, channel; };

long long fastestDispatch(int n, const std::vector<Link>& links,
    const std::array<std::array<int,3>,3>& penalty, int source, int target) {
    constexpr int NONE=3;
    constexpr long long INF=std::numeric_limits<long long>::max()/4;
    std::vector<std::vector<Link>> adj(n);
    for(const auto& e:links) adj[e.from].push_back(e);
    std::vector<std::array<long long,4>> dist(n);
    for(auto& row:dist) row.fill(INF);
    using State=std::tuple<long long,int,int>; // time, station, last channel
    std::priority_queue<State,std::vector<State>,std::greater<State>> pq;
    dist[source][NONE]=0;
    pq.emplace(0,source,NONE);
    while(!pq.empty()) {
        auto [d,u,last]=pq.top();
        pq.pop();
        if(d!=dist[u][last]) continue;
        if(u==target) return d;
        for(const auto& e:adj[u]) {
            if(last==e.channel) continue;
            long long cost=static_cast<long long>(e.time);
            if(last!=NONE) cost+=penalty[last][e.channel];
            long long nd=d+cost;
            if(nd<dist[e.to][e.channel]) {
                dist[e.to][e.channel]=nd;
                pq.emplace(nd,e.to,e.channel);
            }
        }
    }
    return -1;
}
