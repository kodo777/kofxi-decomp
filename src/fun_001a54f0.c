#include "symbols.h"
#include "port.h"

#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()
typedef struct RB { struct RB *prev; struct RB *next; unsigned addr; int state; unsigned size; } RB;
extern struct { RB *head; int pad; } g_9eb8a4[];

/* heap_arenaResize 0x1A54F0, 432 bytes */
/* desc: Shrinks or grows an arena block in place using the following free block. */
unsigned heap_arenaResize(int *id, unsigned addr, unsigned sz)
{
    RB *b = g_9eb8a4[*id].head;
    unsigned d;
    RB *n;
    RB *t;
    RB *m;
    unsigned e;
    int *st;

    if (sz & 0x3F) {
        sz = (sz + 0x40) & ~0x3F;
    }
    while (b != 0) {
        if (b->addr == addr) {
            if (b->size == sz) {
                return addr;
            }
            if (sz < b->size) {
                d = b->size - sz;
                n = b->next;
                if (n->state == 1) {
                    n->addr = n->addr - d;
                    b->next->size = b->next->size + d;
                } else {
                    n = (RB *)pool_allocSlot9eb900();
                    n->state = 1;
                    n->size = d;
                    n->addr = b->addr + sz;
                    n->next = b->next;
                    n->prev = b;
                    t = b->next;
                    if (t != 0) {
                        t->prev = n;
                    }
                    b->next = n;
                }
                b->size = sz;
                return addr;
            }
            e = sz - b->size;
            m = b->next;
            st = &m->state;
            if (*st == 1) {
                if (m->size < e) {
                    return 0;
                }
                if (m->size == e) {
                    *st = 0;
                    b->next->next->prev = b;
                    b->next = b->next->next;
                } else {
                    m->addr = m->addr + e;
                    b->next->size = b->next->size - e;
                }
                b->size = sz;
                return addr;
            }
            return 0;
        }
        b = b->next;
    }
    ((Unal *)0)->v = 1;   /* the PS2 takes an address error here and never returns */
    PORT_FIX(__builtin_trap();)
}
