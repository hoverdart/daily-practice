#include <array>
#include <vector>
#include <stdexcept>

struct Link { int from, to, time, channel; };

long long fastestDispatch(int n, const std::vector<Link>& links,
    const std::array<std::array<int,3>,3>& penalty, int source, int target) {
    // TODO: Model which arrivals can take which outgoing links.
    (void)n; (void)links; (void)penalty; (void)source; (void)target;
    throw std::logic_error("Implement fastestDispatch");
}
