# Reasoning — Split Alternating Audit Chain

## Recognition
A singly linked chain, stable ordering, and reuse of node identities suggest pointer rewiring rather than copying values. Two independent tails permit constant-time append.

## Baseline vs optimal
Collect references in an array, then relink by parity: O(n) time and O(n) extra space. Repeatedly scanning each output for its tail costs O(n²). Instead keep two sentinel heads and two tail references. Before unlinking a node, save its successor. Detach it, append to the correct tail, toggle parity, continue from the saved successor.

## Correctness invariant
After processing i nodes, the even and odd chains contain exactly the already-processed nodes of their respective index parity, in increasing original index order. Each tail points to the final node (or sentinel if empty), and its next is null. The saved head is the first unprocessed node. Each step preserves this partition. At termination the invariant covers all nodes.

## Complexity
O(n) time: each original node is visited once; O(1) auxiliary space: two sentinel nodes, four references plus a few locals and a two-element output array. Ω(n) worst-case links must be inspected/changed.

## Common mistakes
Using value parity; forgetting to advance tails; overwriting next before saving it; leaving cross-links or cycles; allocating replacement nodes; treating a singleton as two nonempty lists. Java references are passed by value: mutating an object's next changes the object, but reassigning a local reference does not change the caller's head.

## CS61B connections
SLLists, sentinel nodes, pointer/reference semantics, invariants, constant-time insertion with a tail. Tests check object identity using ==, not just record values.
