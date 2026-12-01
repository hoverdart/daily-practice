# Reasoning — Minimum Relay Rating Within a Hop Budget

## Recognition
The objective is a bottleneck (maximum edge rating), not the sum of weights. The hop budget introduces another constraint, so keeping only the smallest bottleneck at each vertex can discard a shorter, higher-rated prefix needed to finish. A capacity threshold turns weighted edges into a yes/no eligibility rule, and the remaining objective is minimum hop count on an unweighted directed graph. Feasibility is monotonic: increasing capacity never deletes usable edges.

## Baseline vs optimal
Enumerating paths can be exponential. A better baseline is rolling DP by hop count: best[k][v] is the minimum bottleneck among walks of at most k edges; copy the previous row, then for each edge u→v of rating w relax with max(best[k-1][u],w). This takes O(H'(V+E)) time and O(V) extra space for H'=min(H,V-1). It is the independent small-case test oracle. It is too slow for long budgets and large graphs.

Instead build adjacency once. Given C, BFS only along edges with rating ≤ C. Return true if t is discovered at distance ≤ H; do not expand vertices whose distance already equals H. Binary search the first feasible integer capacity in [0,W]. If even W fails, return -1. Handle s=t first. With the stated bounded integer ratings, there are at most 30 midpoint checks plus the maximum-capacity check.

## Core invariants
BFS uses FIFO order; first discovery fixes the fewest eligible edges from s. Mark at enqueue, so each vertex enters at most once. At a fixed capacity, a shorter prefix at the same vertex dominates a longer one because every continuation uses the same edges and consumes the same remaining hops. Removing cycles from a walk never increases its rating or hop count, so a feasible simple path of at most V-1 edges exists. Binary search maintains that the smallest feasible C lies within [lo,hi]; true at mid permits hi=mid, false implies lo=mid+1. Thus the returned lo is minimal. For a directed network, follow only outgoing links.

## Complexity
Adjacency construction O(V+E); each feasibility scan O(V+E), including resetting distance. At most O(log(W+2)) scans for W up to 10^9. Total O((V+E) log(W+2)) time; O(V+E) extra space, including adjacency arrays, distances and a FIFO array. This is a scalable target solution for the bounded rating domain; no claim of a general lower bound matching the log factor. A sorted distinct-rating search is an alternative with sorting overhead.

## Common mistakes
Minimizing sum rather than maximum; using DFS to claim shortest hops; marking visited only at dequeue; forgetting directed edges or zero ratings; requiring exactly H hops instead of at most; treating s=t as impossible when H=0; allocating V×H; doing binary search without checking that any capacity is feasible; using a priority queue keyed only by bottleneck under a hop constraint. The reference uses array-backed adjacency (head, next, to, w) and a preallocated FIFO queue to avoid boxing at scale; ArrayList and ArrayDeque are equally valid for an interview implementation.

## CS61B connections
Graph ADT and adjacency lists, BFS/marked/distTo, queue semantics, shortest paths on unit-weight graphs, binary-search invariants and cost models. This is an interview extension of standard BFS and binary search on sorted data.
