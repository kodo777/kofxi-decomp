/* NON-MATCHING best attempt: 99.4%: only tail compare differs (target lhu v0/andi v1/slt v0,v1 + bnezl; ours swaps regs, inverts branch). volatile Pair best on stack + separate g_35e3b0/g_35e3b2 shorts needed; tried < and >= forms */
#include "symbols.h"

typedef struct Slot {
    unsigned char f0;
    char pad0[0x414A - 1];
    unsigned char f414a;
    char pad1[0x4180 - 0x414B];
} Slot;

typedef struct Pair {
    short a;
    short b;
} Pair;

extern Slot g_415dc0[14];
extern short g_35e3b0; /* 0x35E3B0 */
extern short g_35e3b2; /* 0x35E3B2 */

/* FUN_0014ce20 0x14CE20, 208 bytes */
unsigned char FUN_0014ce20(unsigned char a, unsigned char b, unsigned char c)
{
    volatile Pair best;
    unsigned char i;

    best.a = g_35e3b0;
    best.b = g_35e3b2;
    if (a > b) {
        return 0xff;
    }
    for (i = a; i < b; i++) {
        Slot *s = &g_415dc0[i];
        if (s->f0 == 0) {
            return i;
        }
        if (s->f414a < (unsigned short)best.b) {
            best.a = i;
            best.b = s->f414a;
        }
    }
    if ((unsigned short)best.b < c) {
        return best.a;
    }
    return 0xff;
}
