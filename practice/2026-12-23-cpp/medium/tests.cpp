#include <cassert>
#include <iostream>
#include <random>
#include <vector>
#include <climits>
#include "solution.cpp"

static long long brute(const std::vector<int>& a,long long k) {
    long long ans=0;
    for(std::size_t l=0;l<a.size();++l) {
        long long pairs=0;
        for(std::size_t r=l;r<a.size();++r) {
            for(std::size_t j=l;j<r;++j) if(a[j]==a[r]) ++pairs;
            if(pairs<=k) ++ans;
        }
    }
    return ans;
}
static void check(const std::vector<int>& a,long long k,long long want) {
    assert(countQuietSpans(a,k)==want);
}
int main() {
    check({},0,0);
    check({7,7,7},1,5);
    check({1,2,1,2},0,7);
    check({9,9},10,3);
    check({INT_MIN,INT_MAX,INT_MIN},1,6);
    check({1,1,1,1},3,9);
    std::mt19937 rng(20261224);
    for(int t=0;t<500;++t) {
        std::vector<int> a(rng()%25);
        for(int& x:a) x=static_cast<int>(rng()%7)-3;
        long long k=rng()%45;
        check(a,k,brute(a,k));
    }
    std::vector<int> large(200000,7);
    check(large,0,200000);
    check(large,1000000000000LL,20000100000LL);
    std::cout<<"PASS medium: 500 randomized + 6 fixed + 2 stress\n";
}
