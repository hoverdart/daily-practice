#include <stddef.h>
typedef struct Node { int id; struct Node *next; } Node;
Node *compact_runs(Node *head) {
    Node dummy = {0, head};
    Node *tail = &dummy;
    while (head) {
        while (head->next && head->id == head->next->id) head = head->next;
        tail->next = head;
        tail = head;
        head = head->next;
    }
    tail->next = NULL;
    return dummy.next;
}
