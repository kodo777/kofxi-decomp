/* NON-MATCHING best attempt: best 94.4%: pass-4 retry: '#pragma opt_unroll_loops off' keeps the 2-byte clear loop (bnez, unsigned n) and a single best.b load with 'if (c == bb) return hi.idx; return best.a;' fixes the tail; left: loop regs (target p=v1 n=v0 with li 2 after the loads; ours p=a4 n=a3 li first) and the pragma adds one nop (after 'sh a1,14(sp)' in the main loop), 8 bytes long. Pragma only on an inline helper does not stop the unroll; opt_unroll_count 1 does nothing */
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

static inline void clr(volatile unsigned char *p, int n)
{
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
    {
        volatile unsigned char *p = &hi.idx;
        unsigned int n = 2;
        if (p != 0) {
            do {
                *p = 0;
                n--;
                p++;
            } while (n != 0);
        }
    }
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
