/* NON-MATCHING best attempt: best 94.4%: pass-5 parked retry (3 attempts, no change): moving the clear loop before/after the best.a/best.b loads, an inline clr(p,unsigned n) helper under file-wide opt_unroll_loops off, and a memset-style clr(volatile void *, sizeof hi) with an internal pointer copy all give identical code (ours p/n in a3/a4 + li 2 first, target v1/v0 + li 2 after the loads; target avoids $8-$11 entirely: slot base t0, idx t1, ours a4/a5; plus one extra nop). Untried: removing volatile from best/hi with another unroll stopper, extra params, permuter on reg alloc */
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
    if (p != 0) {
        do {
            *p = 0;
            n--;
            p++;
        } while (n != 0);
    }
}

#pragma opt_unroll_loops off
/* FUN_0014cf30 0x14CF30, 336 bytes */
unsigned char FUN_0014cf30(unsigned char a, unsigned char b, unsigned char c)
{
    volatile Pair best;
    volatile Best hi;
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
