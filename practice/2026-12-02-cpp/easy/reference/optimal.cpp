#include <algorithm>
#include <utility>
#include <vector>

std::vector<long long> alertSpreads(const std::vector<std::pair<char,int>>& ops) {
    struct Frame { int lo, hi; };
    std::vector<Frame> st;
    std::vector<long long> out;
    for (const auto& [op, x] : ops) {
        if (op == 'P') {
            if (st.empty()) st.push_back({x,x});
            else st.push_back({std::min(x,st.back().lo), std::max(x,st.back().hi)});
        } else if (op == 'O') {
            st.pop_back();
        } else {
            out.push_back(static_cast<long long>(st.back().hi) - st.back().lo);
        }
    }
    return out;
}
