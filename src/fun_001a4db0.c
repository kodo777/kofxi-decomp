#include "symbols.h"

typedef struct PNode {
    struct PNode *prev;
    struct PNode *next;
    int key;
    int used;
    int size;
} PNode;

/* pool_freeBlockCoalesce 0x1A4DB0, 208 bytes */
void pool_freeBlockCoalesce(int key)
{
    PNode *n = (PNode *)g_9eb8f0;
    PNode *p;
    PNode *q;

    for (; n != 0; n = n->next) {
        if (n->key == key) {
            n->used = 1;
            p = n->prev;
            q = n->next;
            if (p != 0 && p->used == 1) {
                p->size = p->size + n->size;
                p->next = n->next;
                if (q != 0)
                    q->prev = p;
                n->used = 0;
                n = p;
            }
            if (q != 0 && q->used == 1) {
                n->size = n->size + q->size;
                n->next = q->next;
                if (q->next != 0)
                    q->next->prev = n;
                q->used = 0;
            }
            return;
        }
    }
}
