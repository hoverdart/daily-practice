# Mandatory Inspection Corridor

A directed network contains ordinary edges and marked inspection edges. A shipment must travel from station s to station t while traversing exactly one marked edge in total. Ordinary edges may be traversed any number of times. Each edge has a nonnegative integer cost.

Implement `mandatory_inspection(n, edges, s, t) -> tuple[int,int] | None`. Every edge is (u,v,w,marked), where marked is a boolean. Return (minimum total cost, index of the marked edge used), with indices based on the original zero-based edges list. Break ties in total cost by smaller marked edge index. Return None if no qualifying walk exists.

Walks may revisit vertices, including s and t, and may traverse self-loops. Parallel edges remain distinct. Even when s=t, a qualifying walk must use exactly one marked traversal; the empty walk is not valid. Do not mutate edges.

## Examples
- n=4, edges=[(0,1,1,False),(1,2,0,True),(2,3,1,False),(0,3,0,False)], s=0,t=3 → (2,1). The cheaper direct ordinary edge fails the inspection requirement.
- n=2, edges=[(0,1,2,True),(0,1,2,True)], s=0,t=1 → (2,0).
- n=3, edges=[(0,1,1,True),(1,2,1,True)], s=0,t=2 → None.

## Constraints
- 1 <= n <= 100,000; 0 <= len(edges) <= 200,000.
- All endpoints and s,t are in [0,n).
- 0 <= w <= 10^12.
- Aim for O(n+m log(m+2)) time and O(n+m) space, where m=len(edges). Do not run a shortest-path search separately for every marked edge.

Run `python tests.py`. The starter intentionally raises NotImplementedError.
