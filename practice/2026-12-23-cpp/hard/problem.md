# Cheapest Dispatch Alternatives (Hard / optional)

A dispatch network has n hubs and m directed links, each with a strictly positive integer travel cost. Links are individually identified by their position in the input; parallel links are allowed. From hub s to hub t, return both the minimum travel cost and the number of distinct minimum-cost routes modulo 1,000,000,007. Routes differ if their sequences of link IDs differ. If t is unreachable, return {-1,0}. The empty route from s to s costs zero and counts once.

Implement `std::pair<long long,int> cheapestAlternatives(int n, const std::vector<std::tuple<int,int,int>>& links, int s, int t)`, where each tuple is (from,to,cost).

Example: n=4, links [(0,1,2),(0,2,1),(1,3,1),(2,3,2),(0,3,4)], s=0,t=3 -> {3,2}. Two identical parallel links from 0 to 1 of cost 5 yield {5,2}.

Constraints: 1 <= n <= 100,000; 0 <= m <= 200,000; vertices 0..n-1; 1 <= cost <= 10^9. Self-loops allowed. Target O((n+m) log(n+m)) time. Do not enumerate all routes on large inputs.
