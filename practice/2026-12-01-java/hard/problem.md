# Minimum Relay Rating Within a Hop Budget

A directed relay network has n stations (0 through n-1). Each directed link has a nonnegative integer rating; a transmitter of capacity C can traverse a link exactly when its rating is ≤ C. You have a budget of at most H links to travel from source s to destination t. Find the smallest nonnegative integer capacity that permits such a walk, or -1 if impossible. A zero-link walk is allowed and costs capacity 0. Links are one-way; parallel links and self-loops are allowed.

Implement `public static int minRating(int n, int[][] edges, int s, int t, int H)`. Each edge is [from,to,rating]. Do not mutate edges.

Constraints: 1 ≤ n ≤ 100,000; 0 ≤ edges.length ≤ 200,000; 0 ≤ rating ≤ 1,000,000,000; 0 ≤ H ≤ 1,000,000,000; s,t and all endpoints valid.

Example: n=4, edges=[[0,1,3],[1,2,3],[2,3,3],[0,3,9]], s=0,t=3.
- H=2 → 9 (the three-link low-rating path is too long).
- H=3 → 3.
- H=0 → -1.
- s=t, any H → 0.

With edges=[[0,1,0]], n=2, s=0,t=1,H=1, the answer is 0.

Target O((V+E) log(W+2)) time where W is the largest rating, O(V+E) auxiliary space. Avoid enumerating paths or allocating a table of size V×H. Run `javac Solution.java TestSolution.java && java TestSolution`.
