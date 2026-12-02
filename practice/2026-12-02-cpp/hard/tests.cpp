#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <limits>
#include <random>
#include <vector>
#include "solution.cpp"

using Penalty=std::array<std::array<int,3>,3>;
// Independent synchronous Bellman-Ford on the explicitly expanded graph.
static long long oracle(int n,const std::vector<Link>& es,const Penalty& p,int s,int t) {
    constexpr long long INF=std::numeric_limits<long long>::max()/4;
    std::vector<long long> d(4*n,INF);
    d[4*s+3]=0;
    for(int step=0;step<4*n-1;++step) {
        auto next=d;
        for(const auto& e:es) for(int last=0;last<4;++last) {
            if(last==e.channel || d[4*e.from+last]==INF) continue;
            long long w=static_cast<long long>(e.time)+(last==3?0:p[last][e.channel]);
            auto& v=next[4*e.to+e.channel];
            v=std::min(v,d[4*e.from+last]+w);
        }
        if(next==d) break;
        d.swap(next);
    }
    auto best=*std::min_element(d.begin()+4*t,d.begin()+4*t+4);
    return best==INF?-1:best;
}
static void check(int n,const std::vector<Link>& es,const Penalty& p,int s,int t) {
    assert(fastestDispatch(n,es,p,s,t)==oracle(n,es,p,s,t));
}
int main() {
    Penalty z{};
    std::vector<Link> e{{0,1,1,0},{0,1,4,1},{1,3,1,0},{0,2,10,2},{2,3,2,1}};
    assert(fastestDispatch(4,e,z,0,3)==5);
    Penalty p{}; p[1][0]=3;
    assert(fastestDispatch(4,e,p,0,3)==8);
    assert(fastestDispatch(3,{{0,1,1,0},{1,2,1,0}},z,0,2)==-1);
    assert(fastestDispatch(3,{{0,1,1,0},{1,2,1,0},{1,1,2,1}},z,0,2)==4);
    check(1,{},z,0,0); check(3,{},z,0,2);
    check(3,{{0,1,0,0},{1,0,0,1},{1,2,0,2}},z,0,2);
    Penalty big{}; big[0][1]=1000000000;
    assert(fastestDispatch(3,{{0,1,1000000000,0},{1,2,1000000000,1}},big,0,2)==3000000000LL);
    check(3,{{0,1,0,2},{0,1,0,1},{1,2,0,2}},z,0,2);
    std::mt19937 rng(20261204);
    for(int q=0;q<2000;++q) {
        int n=1+rng()%9,m=rng()%45;
        std::vector<Link> es;
        for(int i=0;i<m;++i) es.push_back({static_cast<int>(rng()%n),static_cast<int>(rng()%n),
            static_cast<int>(rng()%15),static_cast<int>(rng()%3)});
        Penalty pen{};
        for(auto& row:pen) for(int& x:row) x=rng()%10;
        int s=rng()%n,t=rng()%n;
        check(n,es,pen,s,t);
    }
    int n=100000;
    std::vector<Link> chain;
    for(int i=0;i+1<n;++i) chain.push_back({i,i+1,1000000000,i%2});
    Penalty switchCost{}; switchCost[0][1]=2; switchCost[1][0]=2;
    assert(fastestDispatch(n,chain,switchCost,0,n-1)==1000000000LL*(n-1)+2LL*(n-2));
    assert(fastestDispatch(n,chain,z,n-1,0)==-1);
    std::cout<<"PASS hard: 2000 randomized + 9 fixed + 2 stress\n";
}
