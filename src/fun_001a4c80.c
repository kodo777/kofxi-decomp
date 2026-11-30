#include "symbols.h"

typedef struct MemBlk {
    struct MemBlk *prev;
    struct MemBlk *next;
    unsigned int addr;
    int state;
    unsigned int size;
} MemBlk;

/* desc: Allocates a 64-byte-rounded block from the end of the last free heap block that is large enough. */
int heap_allocFromTop64(int a)
{
    unsigned int sz = a;
    MemBlk *p = (MemBlk *)g_9eb8f0;
    MemBlk *n;
    MemBlk *t;

    if (sz & 0x3F) {
        sz = (sz + 0x40) & ~0x3F;
    }
    while ((t = p->next) != 0) {
        p = t;
    }
    if (p != 0) {
        do {
            if (p->state == 1 && p->size >= sz) {
                break;
            }
            p = p->prev;
        } while (p != 0);
    }
    if (p == 0) {
        return 0;
    }
    if (sz < p->size) {
        n = (MemBlk *)pool_allocSlot9eb900();
        n->state = 2;
        n->size = sz;
        n->addr = p->addr + (p->size - sz);
        n->next = p->next;
        n->prev = p;
        p->size = p->size - sz;
        if (p->next != 0) {
            p->next->prev = n;
        }
        p->next = n;
    }
    return n->addr;
}
