#include "symbols.h"

/* opt_foldconstants off around the function (found by scripts/optsweep.py --parked, 2026-11-25): without it the function is 2 words shorter */
#pragma push
#pragma opt_foldconstants off

#define P ((char *)g_1c0a480)
#define Q64(o) (*(long long *)(P + (o)))
#define W(o) (*(int *)(P + (o)))
#define ADV(n) (*(char **)&g_1c0a480 += (n))   /* was `P += n`: CodeWarrior takes a cast as an lvalue, gcc does not; same code */

/* FUN_0020b3f0 0x20B3F0, 992 bytes */
void FUN_0020b3f0(int a0, int a1, int a2, int a3, int c0, int c1, int c2, int c3, int a5, int a6, int a7, int a8, int a9)
{
    int y;
    long long f;
    Q64(0) = 4LL | (0x10000000LL << 32);
    Q64(8) = 14;
    Q64(16) = 0;
    Q64(24) = 63;
    {
        unsigned long long lo = (unsigned)(a5 * 512 + 13440);
        unsigned long long hi = (unsigned)(a5 * 4 + 16000);
        Q64(32) = lo | (0x61310000LL | (6LL << 32)) | (hi << 37) | (0x20000000LL << 32);
    }
    Q64(40) = 6;
    f = g_9cb280 ? 1 : 0;
    Q64(48) = (f << 5) | (f << 6);
    Q64(56) = 20;
    Q64(64) = 5;
    Q64(72) = 8;
    Q64(80) = 0x8001LL | (0x60AB4000LL << 32);
    Q64(88) = 0x413413;
    ADV(96);
    W(0) = a6 * 16 + 8;
    W(4) = a7 * 16 + 8;
    W(8) = 0;
    W(12) = 0;
    ADV(16);
    W(0) = c0;
    W(4) = c1;
    W(8) = c2;
    W(12) = c3;
    ADV(16);
    W(0) = a0 * 16 + 27648;
    if (g_9cb280 != 0) {
        int t = a1 * 16 + 28928;
        y = ((t - 32768) * 448 / 480 + 32768) & ~15;
    } else {
        y = a1 * 16 + 28928;
    }
    W(4) = y;
    W(8) = -1;
    W(12) = 0;
    ADV(16);
    W(0) = (a6 + a8) * 16;
    W(4) = (a7 + a9) * 16;
    W(8) = 0;
    W(12) = 0;
    ADV(16);
    W(0) = c0;
    W(4) = c1;
    W(8) = c2;
    W(12) = c3;
    ADV(16);
    W(0) = (a0 + a2) * 16 + 27648;
    if (g_9cb280 != 0) {
        int t = (a1 + a3) * 16 + 28928;
        y = ((t - 32768) * 448 / 480 + 32768) & ~15;
    } else {
        y = (a1 + a3) * 16 + 28928;
    }
    W(4) = y;
    W(8) = -1;
    W(12) = 0;
    ADV(16);
    g_1c0a068 += 1;
}
#pragma pop
