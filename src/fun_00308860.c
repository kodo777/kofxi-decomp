#include "symbols.h"

typedef struct Inner { int pad[3]; int key; } Inner;
typedef struct Node { int pad; struct Node *next; Inner *data; } Node;
typedef struct Owner { int pad[5]; Node *head; } Owner;

/* stage_findNodeById 0x308860, 64 bytes */
/* desc: Returns the list node whose data key equals the given value. */
Node *stage_findNodeById(Owner *o, int key)
{
    Node *n;
    for (n = o->head; n != 0; n = n->next) {
        if (n->data->key == key) {
            return n;
        }
    }
    return 0;
}
