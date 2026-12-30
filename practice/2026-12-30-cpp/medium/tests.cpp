#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <set>
#include "solution.cpp"

static int brute(const std::vector<int>& a,int k) {
    int best=0,n=static_cast<int>(a.size());
    for (int l=0;l<n;++l) {
        std::set<int> seen;
        for (int r=l;r<n;++r) {
            seen.insert(a[r]);
            if (r-l+1-static_cast<int>(seen.size())<=k)
                best=std::max(best,r-l+1);
        }
    }
    return best;
}
static void check(const std::vector<int>& a,int k,int want) {
    assert(longestHandoff(a,k)==want);
}
int main() {
    check({},0,0);
    check({4,4,7,4,8},1,4);
    check({1,1,2,2},0,2);
    check({2,2,2},2,3);
    check({INT_MIN,INT_MAX,INT_MIN},0,2);
    check({1,2,1,2,3,3,4},1,5);
    std::mt19937 rng(20261231);
    for (int t=0;t<500;++t) {
        std::vector<int> a(rng()%40);
        for (auto& x:a) x=static_cast<int>(rng()%9)-4;
        int k=static_cast<int>(rng()%15);
        check(a,k,brute(a,k));
    }
    check(std::vector<int>(200000,42),99999,100000);
    std::vector<int> distinct(200000);
    for (int i=0;i<200000;++i) distinct[i]=i;
    check(distinct,0,200000);
    std::cout<<"PASS medium: 500 randomized + 6 fixed + 2 stress\n";
}
