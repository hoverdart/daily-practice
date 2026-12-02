#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <utility>
#include <vector>
#include "solution.cpp"

using Op = std::pair<char,int>;
static std::vector<long long> oracle(const std::vector<Op>& ops) {
    std::vector<int> st;
    std::vector<long long> out;
    for (auto [op,x] : ops) {
        if (op=='P') st.push_back(x);
        else if (op=='O') st.pop_back();
        else {
            auto [lo,hi]=std::minmax_element(st.begin(),st.end());
            out.push_back(static_cast<long long>(*hi)-*lo);
        }
    }
    return out;
}
static void check(std::vector<Op> ops) {
    const auto before=ops;
    assert(alertSpreads(ops)==oracle(ops));
    assert(ops==before);
}
int main() {
    check({});
    check({{'P',4},{'P',-2},{'Q',0},{'P',9},{'Q',0},{'O',0},{'Q',0}});
    check({{'P',7},{'P',7},{'O',0},{'Q',0}});
    check({{'P',INT_MIN},{'P',INT_MAX},{'Q',0}});
    check({{'P',1},{'O',0},{'P',-7},{'Q',0}});
    std::mt19937 rng(20261202);
    for(int t=0;t<1200;++t) {
        std::vector<Op> ops;
        int h=0;
        for(int j=0;j<100;++j) {
            int choice=rng()%3;
            if(!h || choice==0) {
                ops.emplace_back('P',static_cast<int>(rng()%41)-20);
                ++h;
            } else if(choice==1) { ops.emplace_back('O',0); --h; }
            else ops.emplace_back('Q',0);
        }
        check(ops);
    }
    std::vector<Op> large;
    for(int i=0;i<100000;++i) large.emplace_back('P',i);
    for(int i=0;i<100000;++i) large.emplace_back('Q',0);
    assert(alertSpreads(large)==std::vector<long long>(100000,99999));
    std::cout<<"PASS easy: 1200 randomized + 5 fixed + 1 stress\n";
}
