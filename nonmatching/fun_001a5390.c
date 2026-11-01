/* NON-MATCHING best attempt: best 97.6%: ours 8 bytes shorter; target keeps two dead copies (lw t0,8(a0) at else-block head and lw a0,4(a0) loop-next) that CW drops in ours; tried for/do-while/else/goto/while-find shapes */
#include "symbols.h"

typedef struct HBlk { struct HBlk *prev; struct HBlk *next; unsigned addr; int free; unsigned size; } HBlk;
extern struct { HBlk *head; int pad; } g_9eb8a4[];

/* FUN_001a5390 0x1A5390, 352 bytes */
void FUN_001a5390(int *id, unsigned addr)
{
    HBlk *b = g_9eb8a4[*id].head;
    HBlk *p;
    HBlk *n;
    unsigned r;
    unsigned d;

    for (; b != 0; b = b->next) {
        if (b->addr != addr)
            continue;
        b->free = 1;
        p = b->prev;
        n = b->next;
        if (p != 0) {
            if (p->free == 1) {
                p->size = p->size + b->size;
                p->next = b->next;
                if (n != 0)
                    n->prev = p;
                b->free = 0;
                r = b->addr & 0x3f;
                if (r != 0) {
                    d = 0x40 - r;
                    b->addr = b->addr + d;
                    b->size = b->size - d;
                    b->prev->size = b->prev->size + d;
                }
                b = p;
            } else {
                r = b->addr & 0x3f;
                if (r != 0) {
                    d = 0x40 - r;
                    b->addr = b->addr + d;
                    b->size = b->size - d;
                    b->prev->size = b->prev->size + d;
                }
            }
        }
        if (n != 0) {
            if (n->free == 1) {
                b->size = b->size + n->size;
                b->next = n->next;
                if (n->next != 0)
                    n->next->prev = b;
                n->free = 0;
            }
        }
        break;
    }
}
