/* NON-MATCHING best attempt: best 86.7%: 13-arg GS quad-packet writer (sibling of 0x20b020); ours uses 8 s-regs vs 7 in target, prologue lui/const scheduling differs; tried local pointer for first block, hoisting flag load, reusing 0x20b020 shape */
#include "symbols.h"

#define P ((char *)g_1c0a480)
#define Q64(o) (*(long long *)(P + (o)))
#define W(o) (*(int *)(P + (o)))

/* FUN_0020b3f0 0x20B3F0, 992 bytes */
void FUN_0020b3f0(int a0, int a1, int a2, int a3, int c0, int c1, int c2, int c3, int a5, int a6, int a7, int a8, int a9)
{
    int y;
    long long f;
    char *p = P;
    *(long long *)(p + 0) = 4LL | (0x10000000LL << 32);
    *(long long *)(p + 8) = 14;
    *(long long *)(p + 16) = 0;
    *(long long *)(p + 24) = 63;
    {
        unsigned long long lo = (unsigned)(a5 * 512 + 13440);
        unsigned long long hi = (unsigned)(a5 * 4 + 16000);
        *(long long *)(p + 32) = lo | (0x61310000LL | (6LL << 32)) | (hi << 37) | (0x20000000LL << 32);
    }
    *(long long *)(p + 40) = 6;
    f = g_9cb280 != 0;
    p = P;
    *(long long *)(p + 48) = (f << 5) | (f << 6);
    Q64(56) = 20;
    Q64(64) = 5;
    Q64(72) = 8;
    Q64(80) = 0x8001LL | (0x60AB4000LL << 32);
    Q64(88) = 0x413413;
    P += 96;
    W(0) = a6 * 16 + 8;
    W(4) = a7 * 16 + 8;
    W(8) = 0;
    W(12) = 0;
    P += 16;
    W(0) = c0;
    W(4) = c1;
    W(8) = c2;
    W(12) = c3;
    P += 16;
    W(0) = a0 * 16 + 27648;
    if (g_9cb280 != 0) {
        int t = a1 * 16 + 28928 - 32768;
        int u = t * 448 / 480 + 32767;
        y = (u + 1) & ~15;
    } else {
        y = a1 * 16 + 28928;
    }
    W(4) = y;
    W(8) = -1;
    W(12) = 0;
    P += 16;
    W(0) = (a6 + a8) * 16;
    W(4) = (a7 + a9) * 16;
    W(8) = 0;
    W(12) = 0;
    P += 16;
    W(0) = c0;
    W(4) = c1;
    W(8) = c2;
    W(12) = c3;
    P += 16;
    W(0) = (a0 + a2) * 16 + 27648;
    if (g_9cb280 != 0) {
        int t = (a1 + a3) * 16 + 28928 - 32768;
        y = (t * 448 / 480 + 32767 + 1) & ~15;
    } else {
        y = (a1 + a3) * 16 + 28928;
    }
    W(4) = y;
    W(8) = -1;
    W(12) = 0;
    P += 16;
    g_1c0a068 += 1;
}
