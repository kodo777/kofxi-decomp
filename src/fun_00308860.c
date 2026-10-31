#include "symbols.h"

typedef struct Inner { int pad[3]; int key; } Inner;
typedef struct Node { int pad; struct Node *next; Inner *data; } Node;
typedef struct Owner { int pad[5]; Node *head; } Owner;

/* FUN_00308860 0x308860, 64 bytes */
Node *FUN_00308860(Owner *o, int key)
{
    Node *n;
    for (n = o->head; n != 0; n = n->next) {
        if (n->data->key == key) {
            return n;
        }
    }
    return 0;
}
