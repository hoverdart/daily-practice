#include <vector>
#include <utility>
#include <unordered_map>

std::pair<int,int> repeatAlert(const std::vector<int>& ids, int reach) {
    std::unordered_map<int,int> last;
    for (int j=0; j<static_cast<int>(ids.size()); ++j) {
        auto it=last.find(ids[j]);
        if (it!=last.end() && j-it->second<=reach) return {it->second,j};
        last[ids[j]]=j;
    }
    return {-1,-1};
}
