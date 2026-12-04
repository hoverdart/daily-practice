# Recognition and optimal reasoning

## Recognition signals
Many prefix lookups against one fixed collection signal a trie (prefix tree). A hash map of entire words solves exact-match queries, not arbitrary prefixes. A node represents the path's prefix; its counter measures how many inserted records share it.

## Brute force vs optimal
For each query, scan all words using startsWith. This repeats prefix comparisons; worst-case O(W Q L) for W words, Q queries and maximum compared length L. Sorting and binary-searching the prefix range is another valid approach, but comparison costs depend on string length. Materializing every prefix as a string in a map can cost quadratic character work for one long word.

Instead, start at a root, increment its count once per record, follow/create one child per character and increment every traversed node. For queries, walk the path; a missing child means zero. No terminal flag is necessary because we count all words passing through a node, including words ending there.

## Correctness invariant
After inserting any number of records, each node's count equals the number of those records starting with its represented prefix. Inserting a word visits exactly its prefixes, including the empty one, so it increments precisely the counters that should change. Query traversal finds that node or detects that no matching prefix exists.

## Complexity
Let S be total word characters, T total query characters, W and Q the numbers of strings. Expected O(W+Q+S+T) time with Map operations treated as expected constant time, O(S+1) auxiliary space for trie nodes/edges and O(Q) output. A fixed alphabet array is an alternative with a larger constant memory cost. This time is worst-case input-linear up to dictionary assumptions.

## Common mistakes
- Incrementing only terminal counts or deduplicating records.
- Forgetting the root count for empty queries.
- Reusing a single children Map for all nodes.
- Using recursive insertion for extremely long codes.
- Repeatedly building substrings rather than following characters.

## CS61B connections
Tries generalize rooted trees to string-key lookup; maps store sparse child links. Contrast with BST comparisons, hash tables, and linear scans. The invariant mirrors a subtree aggregate and the tests exercise duplicate and boundary semantics.
