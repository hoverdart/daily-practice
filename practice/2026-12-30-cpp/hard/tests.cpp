#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <random>
#include <queue>
#include <vector>
#include "solution.cpp"

using Edges=std::vector<std::array<int,3>>;
static std::vector<long long> brute(int n,const Edges& e,int s) {
    std::vector<int> thresholds{0};
    for (auto a:e) thresholds.push_back(a[2]);
    std::sort(thresholds.begin(),thresholds.end());
    thresholds.erase(std::unique(thresholds.begin(),thresholds.end()),thresholds.end());
    std::vector<long long> ans(n,-1);
    for (int t:thresholds) {
        std::vector<std::vector<int>> adj(n);
        for (auto [u,v,w]:e) if (w<=t) adj[u].push_back(v);
        std::vector<bool> seen(n,false);
        std::queue<int> q;
        q.push(s);
        seen[s]=true;
        while (!q.empty()) {
            int u=q.front(); q.pop();
            if (ans[u]==-1) ans[u]=t;
            for (int v:adj[u]) if (!seen[v]) { seen[v]=true; q.push(v); }
        }
    }
    return ans;
}
static void check(int n,const Edges& e,int s,const std::vector<long long>& want) {
    assert(leastCongestion(n,e,s)==want);
}
int main() {
    check(1,{},0,{0});
    check(4,{{0,1,6},{0,2,4},{2,1,4},{1,3,2},{2,3,9}},0,{0,4,4,4});
    check(3,{{1,2,0}},1,{-1,0,0});
    check(3,{{0,1,9},{0,1,0},{1,0,0},{1,2,1000000000}},0,{0,0,1000000000});
    check(3,{{1,1,0},{1,2,4},{2,0,2}},1,{4,0,4});
    std::mt19937 rng(20261232);
    for (int t=0;t<400;++t) {
        int n=1+static_cast<int>(rng()%10),s=static_cast<int>(rng()%n);
        Edges e;
        for (unsigned i=0,m=rng()%40;i<m;++i)
            e.push_back({static_cast<int>(rng()%n),static_cast<int>(rng()%n),static_cast<int>(rng()%12)});
        check(n,e,s,brute(n,e,s));
    }
    Edges e;
    for (int i=0;i<99999;++i) e.push_back({i,i+1,i%100});
    std::vector<long long> want(100000);
    for (int i=1;i<100000;++i) want[i]=std::min(i-1,99);
    check(100000,e,0,want);
    std::cout<<"PASS hard: 400 randomized + 5 fixed + 1 stress\n";
}
