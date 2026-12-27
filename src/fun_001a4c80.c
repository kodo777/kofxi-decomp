#include "symbols.h"
#include "port.h"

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
    } else {
        /* an exact fit (sz == p->size) leaves n unset; n lives in v0, so the PS2 returns ((MemBlk *)caller's v0)->addr and
           leaves the block free: a latent bug of the original. At the six scene_LeaderSelectCharaLoadTask calls v0 is
           0x180000, giving 0x42882 (unaligned, in kernel memory), which the port cannot reproduce. Not taken on the
           Practice and attract routes (8 calls, 2026-12-27). */
        PORT_DEAD("heap_allocFromTop64: exact fit (the original returns a word read through the caller's v0)");
    }
    return n->addr;
}
