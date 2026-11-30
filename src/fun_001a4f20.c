#include "symbols.h"

typedef struct RNode {
    struct RNode *prev;
    struct RNode *next;
    int addr;
    int state;
    unsigned int size;
} RNode;

/* heap_resizeBlock 0x1A4F20, 416 bytes */
/* desc: Shrinks or grows a heap block in place using the following free block. */
int heap_resizeBlock(int addr, unsigned int size)
{
    RNode *n;
    RNode *m;
    RNode *t;
    unsigned int d;
    int *st;

    n = (RNode *)g_9eb8f0;
    if (size & 0x3F) {
        size = (size + 0x40) & ~0x3F;
    }
    for (; n != 0; n = n->next) {
        if (n->addr != addr) {
            continue;
        }
        if (n->size == size) {
            return addr;
        }
        if (size < n->size) {
            d = n->size - size;
            m = n->next;
            if (m->state == 1) {
                m->addr -= d;
                n->next->size += d;
            } else {
                m = (RNode *)pool_allocSlot9eb900();
                m->state = 1;
                m->size = d;
                m->addr = n->addr + size;
                m->next = n->next;
                m->prev = n;
                t = n->next;
                if (t != 0) {
                    t->prev = m;
                }
                n->next = m;
            }
            n->size = size;
            return addr;
        }
        d = size - n->size;
        m = n->next;
        st = &m->state;
        if (m->state == 1) {
            if (m->size < d) {
                return 0;
            }
            if (m->size == d) {
                *st = 0;
                n->next->next->prev = n;
                n->next = n->next->next;
            } else {
                m->addr += d;
                n->next->size -= d;
            }
            n->size = size;
            return addr;
        }
        return 0;
    }
    return 0;
}
