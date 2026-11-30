#include "symbols.h"

typedef struct N9f { struct N9f *prev; struct N9f *next; unsigned addr; int state; unsigned size; } N9f;
extern struct { N9f *head; int pad; } g_9eb8a4[];

/* heap_arenaAlloc 0x1A5270, 288 bytes */
/* desc: First-fit allocates a 64-byte-rounded block from the arena selected by id. */
int heap_arenaAlloc(int *id, unsigned sz)
{
    N9f *p = g_9eb8a4[*id].head;
    N9f *n;
    N9f *t;

    if (sz & 0x3F) {
        sz = (sz + 0x40) & ~0x3F;
    }
    while (p != 0) {
        if (p->state == 1 && p->size >= sz) {
            p->state = 2;
            if (p->size >= sz) {
                n = (N9f *)pool_allocSlot9eb900();
                n->state = 1;
                n->size = p->size - sz;
                n->addr = p->addr + sz;
                n->next = p->next;
                n->prev = p;
                p->size = sz;
                t = p->next;
                if (t != 0) {
                    t->prev = n;
                }
                p->next = n;
            }
            if (p->addr & 0x3F) {
                *(volatile int *)1 = 1;
            }
            return p->addr;
        }
        p = p->next;
    }
    return 0;
}
