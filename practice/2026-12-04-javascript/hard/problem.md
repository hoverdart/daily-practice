# Backup Depot Coverage

**Hard / stretch · 40–65 minutes**

A region has n stations, numbered 0 through n-1, connected by undirected roads with nonnegative travel times. Some stations host depots; each depot is independently available.

For each station, compute the travel time to its **second-closest distinct depot** by shortest-path distance. A depot may be located at the station itself (distance zero). Equal distances from different depots count separately. If fewer than two distinct depots are reachable, return null for that station.

Implement `backupDepotDistances(n, roads, depots)`. roads is an array of triples [u,v,w], depots is an array of distinct station IDs. Return an array of length n. Parallel roads, self-loops, zero-weight roads and disconnected components are permitted. Do not mutate inputs.

## Examples

- `n=4, roads=[[0,1,1],[1,2,1],[2,3,1]], depots=[0,3]` → `[3,2,2,3]`.
- `n=3, roads=[[0,1,0],[1,2,0]], depots=[0,2]` → `[0,0,0]`. Two distinct depots can tie at distance zero.
- `n=4, roads=[[0,1,2],[2,3,2]], depots=[0,1]` → `[2,2,null,null]`.

## Constraints
- 1 ≤ n ≤ 100,000, 0 ≤ roads.length ≤ 200,000.
- All endpoints are valid; weights are integers in [0, 1,000,000,000].
- 0 ≤ depots.length ≤ n, with no repeated IDs.
- Aim for O((n+m) log(n+m+1)) time and O(n+m) space, where m is the number of roads; running Dijkstra independently from every depot will time out.

Run `node tests.js` from this folder.
