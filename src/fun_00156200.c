#include "symbols.h"

typedef struct Node { struct Node *next; int size; } Node;

/* desc: walks the task work heap merging adjacent free blocks */
void task_mergeFreeWork(void) {
    Node *cur = *(Node **)&g_92f7b8;
    Node *n = cur->next;
    while (n != 0) {
        if (cur->size >= 0) {
            if (n->size >= 0) {
                cur->size = cur->size + n->size;
                cur->next = cur->next->next;
            } else {
                cur = n;
            }
        } else {
            cur = n;
        }
        n = cur->next;
        if (n == 0) break;
    }
}
