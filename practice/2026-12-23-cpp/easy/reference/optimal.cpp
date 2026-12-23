#include <algorithm>
#include <vector>
#include <utility>

long long coveredMinutes(const std::vector<std::pair<int,int>>& slots) {
    if (slots.empty()) return 0;
    auto sorted = slots;
    std::sort(sorted.begin(), sorted.end());
    long long total = 0;
    int left = sorted[0].first, right = sorted[0].second;
    for (std::size_t i = 1; i < sorted.size(); ++i) {
        auto [s,e] = sorted[i];
        if (s > right) {
            total += static_cast<long long>(right) - left;
            left = s;
            right = e;
        } else {
            right = std::max(right,e);
        }
    }
    return total + static_cast<long long>(right) - left;
}
