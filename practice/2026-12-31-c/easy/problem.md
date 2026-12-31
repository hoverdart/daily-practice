# Keep the Latest Run Node
Easy · C11 · 15–20 minutes

A chronological singly linked list contains integer record IDs. Every maximal consecutive run of the same ID is a series of revisions. Keep only the **last original node** of each run, in the original order. Separate runs of the same ID must remain separate. Return the new head, or NULL if the input is empty.

Implement:
```c
typedef struct Node { int id; struct Node *next; } Node;
Node *compact_runs(Node *head);
```

Example: nodes with IDs [4,4,7,7,4] become the original nodes at indices [1,3,4], with IDs [4,7,4]. The first two 4s do not merge with the final 4. A singleton remains unchanged; a run [9,9,9] returns the final node.

Constraints: 0 <= n <= 200,000, acyclic list; IDs are signed ints. You may rewire next pointers but must not allocate, free or modify IDs, and the kept nodes must have their original addresses. Removed nodes remain caller-owned; their next pointers are unspecified. Aim for O(n) time and O(1) auxiliary space.

Run `cc -std=c11 -O2 -Wall -Wextra tests.c -o /tmp/run_easy && /tmp/run_easy` from this directory.
