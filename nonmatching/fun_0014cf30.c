/* NON-MATCHING best attempt: no new gain this pass: target/attempt diff rechecked (94.4%, 336 vs 344 bytes; clr loop nop and li 2 order); no new source form tested. */
/* NON-MATCHING best attempt: best 94.4%: parked retry 2026-11-26 (3 attempts): the optsweep pragma opt_addtogetherconstantpartsoftreeexpressions off is WORSE here (85.7%): it unfolds the g_slots+0x4155 constant that the '- 0' trick folds, so do not use it; best = *(Pair *)&g_35e3b8 struct copy, early-return clr (if (!p) return; do..while), and non-volatile hi (address-taken via clr, still kept in memory) all give identical code. Left: li 2 scheduled before the loads with p/n in a3/a4 (target v1/v0, li 2 after the second lh), and two extra nops (after the clr loop before its exit label, and after the first if body in the slot loop; target has the latter only after the second if). Untried: permuter on reg alloc, writing the clr loop inline without a helper/if, other body orders for the two ifs */
#include "symbols.h"
#include "slot.h"

typedef struct Pair {
    short a;
    short b;
} Pair;

typedef struct Best {
    unsigned char idx;
    unsigned char val;
} Best;

extern short g_35e3b8; /* 0x35E3B8 */
extern short g_35e3ba; /* 0x35E3BA */

#pragma opt_unroll_loops off
static inline void clr(volatile void *dst, unsigned int n)
{
    volatile unsigned char *p = (volatile unsigned char *)dst;
    if (p == 0) {
        return;
    }
    do {
        *p = 0;
        n--;
        p++;
    } while (n != 0);
}

#pragma opt_unroll_loops off
/* FUN_0014cf30 0x14CF30, 336 bytes */
unsigned char FUN_0014cf30(unsigned char a, unsigned char b, unsigned char c)
{
    volatile Pair best;
    Best hi;
    unsigned char i;

    best.a = g_35e3b8;
    best.b = g_35e3ba;
    clr(&hi, sizeof(hi));
    if (a > b) {
        return 0xff;
    }
    hi.idx = a;
    hi.val = g_slots[a].f4155 - 0;
    for (i = a; i < b; i++) {
        Slot *s = &g_slots[i];
        if (s->f0 == 0) {
            return i;
        }
        if (s->f414a < (unsigned short)best.b) {
            best.a = i;
            best.b = s->f414a;
        }
        if (hi.val < s->f4155) {
            hi.val = s->f4155;
            hi.idx = i;
        }
    }
    {
        unsigned short bb = best.b;
        if (c < bb) {
            return 0xff;
        }
        if (c == bb) {
            return hi.idx;
        }
    }
    return best.a;
}
