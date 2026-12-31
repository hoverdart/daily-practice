# Review — Keep the Latest Run Node

## Recognition signals
Consecutive equality means runs, not global deduplication. Original addresses and constant auxiliary space rule out creating a new list. A dummy head simplifies replacing the first node.

## Brute force vs optimal
One could record all node pointers in an array and choose those with a different following ID (or no following node), then link them; O(n) time and O(n) space, violating the space constraint. Instead scan to the last node in each run, append it to the output via tail->next, and advance to the next run. Dummy is automatic storage; its address never escapes. Only its next pointer is returned.

Invariant: the output prefix ends at tail, which is the last original node of each processed run in order; head points to the first unprocessed node. The inner loop visits exactly one maximal run. Appending its last node preserves the invariant. After all runs, terminate the list and return dummy.next. For [4,4,7,7,4], selected addresses are 1,3,4 (zero-based).

## Complexity
O(n) time: each original node is advanced over once. O(1) auxiliary space (dummy and pointers); no allocation.

## Common mistakes
Keeping the first node instead of the last, deleting all duplicate IDs globally, dereferencing head->next when head is NULL, freeing caller-owned storage, accidentally returning &dummy, or losing the unprocessed suffix while rewiring.

## CS61B connections
SLList sentinel nodes, pointer/reference aliasing, representation invariants, linear traversal, and ownership differences between C and garbage-collected Java. Test original node identity, not just values.
