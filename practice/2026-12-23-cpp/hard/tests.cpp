#include <cassert>
#include <functional>
#include <iostream>
#include <limits>
#include <random>
#include <tuple>
#include <utility>
#include <vector>
#include "solution.cpp"

using Links=std::vector<std::tuple<int,int,int>>;
using Result=std::pair<long long,int>;
static Result brute(int n,const Links& links,int s,int t) {
    std::vector<std::vector<std::pair<int,int>>> adj(n);
    for(auto [u,v,w]:links) adj[u].emplace_back(v,w);
    long long best=std::numeric_limits<long long>::max();
    int ways=0;
    std::vector<bool> seen(n,false);
    std::function<void(int,long long)> dfs=[&](int u,long long d) {
        if(d>best) return;
        if(u==t) {
            if(d<best) {best=d; ways=0;}
            ways=(ways+1)%1000000007;
            return;
        }
        seen[u]=true;
        for(auto [v,w]:adj[u]) if(!seen[v]) dfs(v,d+w);
        seen[u]=false;
    };
    dfs(s,0);
    if(ways==0 && best==std::numeric_limits<long long>::max()) return {-1,0};
    return {best,ways};
}
static void check(int n,const Links& a,int s,int t,Result want) {
    assert(cheapestAlternatives(n,a,s,t)==want);
}
int main() {
    check(1,{{0,0,2}},0,0,{0,1});
    check(3,{{0,1,1}},0,2,{-1,0});
    check(4,{{0,1,2},{0,2,1},{1,3,1},{2,3,2},{0,3,4}},0,3,{3,2});
    check(2,{{0,1,5},{0,1,5},{0,1,8}},0,1,{5,2});
    check(4,{{0,1,1000000000},{1,2,1000000000},{2,3,1000000000}},0,3,{3000000000LL,1});
    check(4,{{0,1,10},{0,2,1},{2,1,1},{1,3,1},{0,3,3}},0,3,{3,2});
    std::mt19937 rng(20261225);
    for(int trial=0;trial<400;++trial) {
        int n=1+static_cast<int>(rng()%7);
        Links a;
        for(unsigned i=0,m=rng()%18;i<m;++i)
            a.emplace_back(rng()%n,rng()%n,1+rng()%9);
        int s=rng()%n,t=rng()%n;
        check(n,a,s,t,brute(n,a,s,t));
    }
    Links chain;
    for(int i=0;i<99999;++i) chain.emplace_back(i,i+1,1000000000);
    check(100000,chain,0,99999,{99999000000000LL,1});
    Links doubled;
    int ways=1;
    for(int i=0;i<100;++i) {
        doubled.emplace_back(i,i+1,1); doubled.emplace_back(i,i+1,1);
        ways=(2LL*ways)%1000000007;
    }
    check(101,doubled,0,100,{100,ways});
    std::cout<<"PASS hard: 400 randomized + 6 fixed + 2 stress\n";
}
