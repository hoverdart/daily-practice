#include <cassert>
#include <iostream>
#include <random>
#include <set>
#include <vector>
#include <utility>
#include "solution.cpp"

using Slots = std::vector<std::pair<int,int>>;
static long long brute(const Slots& a) {
    std::set<int> minutes;
    for (auto [s,e] : a) for (int t=s;t<e;++t) minutes.insert(t);
    return static_cast<long long>(minutes.size());
}
static void check(const Slots& a, long long want) {
    assert(coveredMinutes(a)==want);
}
int main() {
    check({},0);
    check({{4,7},{1,5},{9,11}},8);
    check({{2,2},{3,4},{4,6},{3,4}},3);
    check({{-5,-2},{-4,-3},{-2,0}},5);
    check({{-2000000000,2000000000}},4000000000LL);
    std::mt19937 rng(20261223);
    for(int t=0;t<300;++t) {
        Slots a;
        for(unsigned i=0,n=rng()%25;i<n;++i) {
            int s=static_cast<int>(rng()%41)-20;
            a.emplace_back(s,s+static_cast<int>(rng()%15));
        }
        check(a,brute(a));
    }
    Slots large;
    for(int i=199999;i>=0;--i) large.emplace_back(i,i+2);
    check(large,200001);
    std::cout<<"PASS easy: 300 randomized + 5 fixed + 1 stress\n";
}
