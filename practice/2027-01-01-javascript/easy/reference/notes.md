# Mutual Follow Pairs — reference notes

Read only after a genuine attempt.

Recognition: directed relationships, duplicate suppression and reverse-edge membership. Brute force compare all pairs O(E²) or build a dense adjacency matrix O(U²) space, impractical for sparse large IDs. Maintain a Map from source to a Set of distinct targets. Only the first insertion of a directed edge can complete a pair; if its reverse already exists, count it, then insert. Exactly the later of each pair's two first occurrences contributes once; ignore loops. Expected O(E) time and O(E) space under usual hash assumptions. Pitfalls: counting both directions, duplicate deliveries, array indexing by huge IDs, treating self-follow as mutual. CS61B: hash table load factors and sparse adjacency lists. Alternative: sort canonical pairs with direction flags, O(E log E).
