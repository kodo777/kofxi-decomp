/* NON-MATCHING best attempt: 89.2%: CW unrolls the 2-byte zero-init loop (inline helper, volatile, manual loop all unrolled; target keeps loop with null check); tail compare reg order/branch sense differs as in 0x14CE20; hi.val base folds as g_415dc0+0x4155 vs target D_00419F15 */
#include "symbols.h"

typedef struct Slot {
    unsigned char f0;
    char pad0[0x414A - 1];
    unsigned char f414a;
    char pad1[0x4155 - 0x414B];
    unsigned char f4155;
    char pad2[0x4180 - 0x4156];
} Slot;

typedef struct Pair {
    short a;
    short b;
} Pair;

typedef struct Best {
    unsigned char idx;
    unsigned char val;
} Best;

extern Slot g_415dc0[14];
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
        int n = 2;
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
    hi.val = g_415dc0[a].f4155 - 0;
    for (i = a; i < b; i++) {
        Slot *s = &g_415dc0[i];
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
    if (c < (unsigned short)best.b) {
        return 0xff;
    }
    if (c != (unsigned short)best.b) {
        return best.a;
    }
    return hi.idx;
}
