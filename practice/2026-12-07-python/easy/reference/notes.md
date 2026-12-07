# Solution notes

## Recognition signals
Connections only accumulate; queries concern connectivity and component size, not a path or distance. This is an incremental disjoint-set problem. A query after every insertion makes repeated DFS expensive.

## Brute force to efficient approach
Maintain an undirected adjacency list; after each link, traverse every component and record the maximum size. With m links this takes O(m(n+m)) worst-case time and O(n+m) auxiliary space. Instead keep a parent forest, one size per root, and the largest size seen. Find representatives, merge different roots by size, and compress paths during find. The smaller tree is attached to the larger.

Example: after (0,1),(2,3), roots 0 and 2 each represent two vertices. Merging (1,2) combines their sizes to four. A subsequent link (0,3) finds the same representative and changes nothing.

## Invariant and correctness
After each prefix of links, two vertices share a representative exactly when they are connected. Initially every vertex is isolated. An edge between different roots joins precisely their two components; an edge inside a component changes no membership. Path halving changes only pointers within a component, never its membership. Root sizes are exact; non-root sizes are stale and never used. Since components never split, the maximum can change only when two components merge. Appending the maintained maximum therefore answers every query.

## Complexity
Initialization O(n). Weighted union and path halving give amortized O(alpha(n)) per operation, where alpha is the inverse Ackermann function. Total O(n+m alpha(n)) amortized time and O(n) auxiliary space, plus O(m) for the output. This is the standard near-linear incremental connectivity approach.

## Common mistakes
- Adding sizes before checking whether roots match (double-counts repeated links).
- Reading size at an arbitrary vertex rather than its root.
- Attaching an arbitrary internal node instead of the root.
- Returning only the final maximum instead of an answer after every link.
- Starting best at zero when isolated stations exist.

## CS61B connection
Weighted quick union, path compression, connectivity equivalence classes and amortized analysis. Kruskal uses the same find/union primitive to reject cycle-forming edges, although today's problem has no edge sorting. Python: tuple unpacking and swapping roots avoid temporary variables.

## Transfer
If deletions were allowed, ordinary union-find would no longer suffice. If shortest paths were requested, connectivity alone would not answer them.
