#include "symbols.h"

typedef struct MemBlk {
    struct MemBlk *prev;
    struct MemBlk *next;
    int addr;
    int state;
    unsigned int size;
} MemBlk;

/* heap_allocFirstFit64 0x1A4B80, 256 bytes */
int heap_allocFirstFit64(int a)
{
    unsigned int sz = a;
    MemBlk *p = (MemBlk *)g_9eb8f0;
    MemBlk *found = 0;
    MemBlk *n;

    if (sz & 0x3F) {
        sz = (sz + 0x40) & ~0x3F;
    }
    while (p != 0) {
        if (p->state == 1 && p->size >= sz) {
            found = p;
            break;
        }
        p = p->next;
    }
    if (found == 0) {
        return 0;
    }
    found->state = 2;
    if (sz < found->size) {
        n = (MemBlk *)pool_allocSlot9eb900();
        n->state = 1;
        n->size = found->size - sz;
        n->addr = found->addr + sz;
        n->next = found->next;
        n->prev = found;
        found->size = sz;
        if (found->next != 0) {
            found->next->prev = n;
        }
        found->next = n;
    }
    return found->addr;
}
