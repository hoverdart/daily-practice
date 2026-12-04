# Recognition and optimal reasoning

## Recognition signals
Nonnegative weighted distances suggest Dijkstra. Many sources suggest multi-source Dijkstra: seed each depot at distance zero. But a single best label per vertex loses backup information. We need two distinct *source IDs*, not two distinct distance values or two different walks from the same source.

## Brute force vs optimal
Run Dijkstra separately from every depot and keep the two best distances at each vertex. With K depots and a lazy binary heap this can take O(K(n+m) log(n+m+1)) time; even retaining only the current two values cannot fix that time bound. Floyd-Warshall is another small-graph oracle, O(n³) time and O(n²) space.

Instead, seed a min-heap with (0, depot, depot) for each depot. Entries contain distance, vertex, and origin depot. When popped, accept a label only if its origin has not already been accepted at this vertex and fewer than two labels are accepted there. Expand every accepted label along adjacent roads. The second accepted distance is the answer. Leave null where the second label never arrives. The reference uses two typed arrays for accepted origins and a binary heap with swim/sink; only distance is compared.

## Correctness invariant and pruning proof
Conceptually, run Dijkstra over states (vertex, depot), with each depot seeded at its own station. All transition weights are nonnegative. Without pruning, the first pop for a state is its shortest distance. We only need the first two distinct origins per vertex.

Suppose a third origin reaches vertex u via a candidate of length d. Two distinct other origins were already accepted at u with distances ≤ d. For every continuation from u to v of length c, both of those origins have walks to v of lengths ≤ d+c. Thus the third origin's continuation can never be required to make the second-best distance at v smaller. If one of those two labels is itself pruned farther along, it is replaced there by two distinct origins no farther away. This substitution remains valid with ties: only the numeric second distance matters, not which tied source is returned.

Equivalently, view a shortest path from a source to a vertex whose top-two distance is needed. At each intermediate vertex, any discarded prefix has two witnesses no longer than it; extending the witnesses preserves that upper bound. Processing heap entries in nondecreasing distance guarantees those witnesses, or equally good replacements, reach the destination by the candidate distance. Every accepted entry corresponds to a real walk, so the second accepted distance cannot be less than the true second-best distance. The witness property ensures it cannot be greater. Zero-weight edges do not break nondecreasing order; arbitrary tie order is safe because equal distances from distinct origins count.

Duplicate states are skipped: a later walk for an already accepted origin cannot improve it because of the heap order. Never accept two walks from the same source.

## Complexity
Each vertex is expanded at most twice; each undirected adjacency entry is examined at most twice. At most K + 4m heap insertions occur, with each pop/push O(log(n+m+1)). Total O((n+m) log(n+m+1)) time, O(n+m) auxiliary space, O(n) output. Distances stay exact: an accepted label's path cannot repeat a vertex for its origin (that origin would already have been accepted there), so a queued candidate has at most n edges, giving ≤ 10^14. No 32-bit truncation.

## Common mistakes
- Marking a vertex visited after its first origin.
- Treating equal distances as duplicates rather than checking origin identity.
- Running an independent full Dijkstra for each depot.
- Using Array.shift() as a priority queue or sorting the entire queue on every update.
- Dropping source ID from the heap entry or marking states final when enqueued.
- Using a directed adjacency list for undirected roads; using -1 as a real distance rather than null for unreachable.
- Using subtraction with bitwise operators on large weights.

## CS61B connections
Adjacency lists, multi-source shortest paths, binary heap swim/sink, priority ordering, edge relaxation, and runtime analysis. Compare with yesterday's bounded signed-weight problem: here all weights are nonnegative, but state identity and pruning are the hard part. Floyd-Warshall in the test oracle is deliberately independent of the heap implementation.
