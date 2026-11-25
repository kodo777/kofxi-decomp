/* NON-MATCHING best attempt: best 94.4%: same length, only register allocation left (the a0/a1 temps of the first two sd constants 0x1000000000000004/14 are swapped, and a1/a3/v1 and the lui t-regs are swapped in the second half). Levers that worked: (1) then-branch as y=(b<<4)+0x7000; y-=0x8000; y=y*448/480+0x8000&~0xF with the else branch computing y separately keeps +0x7000/-0x8000 unfolded and keeps the beqzl (77.7->82.0%); (2) locals lo4=lo<<4 and u0=(lo<<8)+8 declared at the top, before p (82.0->94.4%). Worse: computing y before the if (merges the branches) plus #pragma opt_arithtransformation off (67.9%, beqz). Next: permuter, or the order of the lo4/u0/hi declarations */
/* this attempt keeps its own declaration of FUN_0031eb30 (it clashes with symbols.h): symbols.h's is renamed out of the way */
#define FUN_0031eb30 FUN_0031eb30_symbols_h
#include "symbols.h"
#undef FUN_0031eb30

#define W(o) (*(int *)(g_1da2a98 + (o)))

/* FUN_0031eb30 0x31EB30, 896 bytes */
void FUN_0031eb30(unsigned short *arg0)
{
    int a = arg0[0];
    int b = arg0[1];
    int c = arg0[2];
    int lo = c & 0xF;
    int hi = c & 0xF0;
    int lo4 = lo << 4;
    int u0 = (lo << 8) + 8;
    long long *p = (long long *)g_1da2a98;
    int y;

    p[0] = 0x1000000000000004LL;
    p[1] = 14;
    p[2] = 0;
    p[3] = 0x3F;
    p[4] = 0x2017E40621423EA0LL;
    p[5] = 6;
    p[6] = 0;
    p[7] = 20;
    p[8] = 5;
    p[9] = 8;
    p[10] = 0x60AB400000008001LL;
    p[11] = 0x513513;
    g_1da2a98 += 0x60;
    W(0) = u0;
    W(4) = (hi << 4) + 8;
    W(8) = 0;
    W(12) = 0;
    g_1da2a98 += 0x10;
    W(0) = 128;
    W(4) = 128;
    W(8) = 128;
    W(12) = 128;
    g_1da2a98 += 0x10;
    W(0) = (a << 4) + 0x6C00;
    if (g_9cb280 != 0) {
        y = (b << 4) + 0x7000;
        y -= 0x8000;
        y = y * 448 / 480 + 0x8000 & ~0xF;
    } else {
        y = (b << 4) + 0x7000;
    }
    W(4) = y;
    W(8) = 0;
    W(12) = 0;
    g_1da2a98 += 0x10;
    W(0) = (lo4 + 0x10) << 4;
    W(4) = (hi + 0x10) << 4;
    W(8) = 0;
    W(12) = 0;
    g_1da2a98 += 0x10;
    W(0) = 128;
    W(4) = 128;
    W(8) = 128;
    W(12) = 128;
    g_1da2a98 += 0x10;
    W(0) = ((a + 0x10) << 4) + 0x6C00;
    if (g_9cb280 != 0) {
        y = ((b + 0x10) << 4) + 0x7000;
        y -= 0x8000;
        y = y * 448 / 480 + 0x8000 & ~0xF;
    } else {
        y = ((b + 0x10) << 4) + 0x7000;
    }
    W(4) = y;
    W(8) = 0;
    W(12) = 0;
    g_1da2a98 += 0x10;
    g_1da2a90++;
}
