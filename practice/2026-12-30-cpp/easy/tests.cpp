#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include "solution.cpp"

using P=std::pair<int,int>;
static P brute(const std::vector<int>& a,int k) {
    for (int j=0;j<static_cast<int>(a.size());++j)
        for (int i=j-1;i>=0 && j-i<=k;--i)
            if (a[i]==a[j]) return {i,j};
    return {-1,-1};
}
static void check(const std::vector<int>& a,int k,P want) {
    assert(repeatAlert(a,k)==want);
}
int main() {
    check({},4,{-1,-1});
    check({7,3,7,7},2,{0,2});
    check({5,9,1,5,5},1,{3,4});
    check({2,2},0,{-1,-1});
    check({INT_MIN,INT_MAX,INT_MIN},2,{0,2});
    std::mt19937 rng(20261230);
    for (int t=0;t<300;++t) {
        std::vector<int> a(rng()%35);
        for (auto& x:a) x=static_cast<int>(rng()%13)-6;
        int k=static_cast<int>(rng()%40);
        check(a,k,brute(a,k));
    }
    std::vector<int> large(200000);
    for (int i=0;i<200000;++i) large[i]=i;
    large.back()=0;
    check(large,199999,{0,199999});
    std::cout<<"PASS easy: 300 randomized + 5 fixed + 1 stress\n";
}
