# Live Workshop Clusters

A workshop starts with n isolated stations numbered 0 through n-1. Each incoming link permanently connects two stations in both directions. After every link, report the size of the largest connected component, including isolated stations.

Implement `largest_clusters(n, links) -> list[int]`. Each link is a pair (a,b). Process links in their original order. Redundant links, parallel links and self-links are allowed and must still produce one output. Do not mutate links.

## Examples
- n=5, links=[(0,1),(2,3),(1,2),(0,3),(3,4)] → [2,2,4,4,5]. The fourth link connects stations already in one cluster.
- n=3, links=[(2,2),(0,1)] → [1,2].
- n=0, links=[] → [].

## Constraints
- 0 <= n <= 200,000; 0 <= len(links) <= 200,000.
- Every endpoint is in [0,n); if n=0, links is empty.
- Aim for nearly linear total time, not a new traversal per link.

Run `python tests.py`. The starter intentionally raises NotImplementedError.
