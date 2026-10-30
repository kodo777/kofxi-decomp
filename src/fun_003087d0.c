#include "symbols.h"

typedef struct Node { char pad[0xC]; struct Node *next; } Node;

Node *list_getLast(Node *n) {
    while (n->next != 0) {
        n = n->next;
    }
    return n;
}
