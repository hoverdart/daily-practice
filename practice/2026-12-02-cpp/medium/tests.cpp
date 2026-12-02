#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>
#include "solution.cpp"

static int oracle(const std::vector<int>& a,long long k) {
    int n=static_cast<int>(a.size()),best=n+1;
    for(int l=0;l<n;++l) {
        long long sum=0;
        for(int r=l;r<n;++r) {
            sum+=a[r];
            if(sum>=k) { best=std::min(best,r-l+1); break; }
        }
    }
    return best==n+1?-1:best;
}
static void check(std::vector<int> a,long long k) {
    const auto before=a;
    assert(shortestRecovery(a,k)==oracle(a,k));
    assert(a==before);
}
int main() {
    check({},1); check({2,-1,2},3); check({4,-5,3,3},6);
    check({-8,-2},1); check({1,2,8,-4},8); check({0,0,1},1);
    check({1000000000,1000000000,1000000000},3000000000LL);
    check({5,-10,2,2,2},6); check({-1,2},2);
    std::mt19937 rng(20261203);
    for(int t=0;t<1800;++t) {
        std::vector<int> a(rng()%55);
        for(int& x:a) x=static_cast<int>(rng()%25)-12;
        check(a,1+rng()%100);
    }
    assert(shortestRecovery(std::vector<int>(200000,1000000000),200000000000000LL)==200000);
    assert(shortestRecovery(std::vector<int>(200000,-1),1)==-1);
    std::vector<int> a(200000,-1); a.back()=9;
    assert(shortestRecovery(a,9)==1);
    std::cout<<"PASS medium: 1800 randomized + 9 fixed + 3 stress\n";
}
