/* NON-MATCHING best attempt: best 80.2%: 10-arg GS quad-packet writer; ours saves one fewer s-reg (952 vs 968 bytes), prologue constant scheduling/regalloc differs; tried if/else order, 64-bit locals, +32767+1 split (folded), flag shift/or form */
#include "symbols.h"

#define P g_1c0a480
#define Q64(o) (*(long long *)(P + (o)))
#define W(o) (*(int *)(P + (o)))

/* FUN_0020b020 0x20B020, 976 bytes */
void FUN_0020b020(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9)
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
    f = g_9cb280 != 0;
    Q64(48) = (f << 5) | (f << 6);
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
    W(0) = 128;
    W(4) = 128;
    W(8) = 128;
    W(12) = a4;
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
    W(0) = 128;
    W(4) = 128;
    W(8) = 128;
    W(12) = a4;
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
