# Split Alternating Audit Chain

You receive a singly linked chain of audit records. Separate it into two chains: records at even zero-based positions (0, 2, 4, ...) and records at odd positions (1, 3, 5, ...). Preserve relative order in each chain and reuse the original node objects. The original chain is consumed; its links may be changed.

Implement `public static Node[] split(Node head)` in Solution.java. Return an array of exactly two heads, even first and odd second. A missing chain has a null head. Each resulting chain must terminate in null; no original node may be lost or shared. Do not allocate replacement data nodes; O(1) auxiliary space is required (a constant number of sentinel nodes is permitted).

Node has public int value and public Node next. Values may repeat and may be any Java int. Input is acyclic, length 0–200,000.

Examples (values shown; positions, not values, decide membership):
- 8 → 8 → -1 → 4 → 2 gives [8 → -1 → 2, 8 → 4].
- 7 → 9 gives [7, 9].
- 5 gives [5, null].
- null gives [null, null].

Target O(n) time and O(1) auxiliary space. Run `javac Solution.java TestSolution.java && java TestSolution`.
