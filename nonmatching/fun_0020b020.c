/* NON-MATCHING best attempt: best 85.4%: second-block reload of P now reproduced with p = (long *)*(__int128 *volatile *)&P; after the flag read (85.0->85.4, the lw lands after lbu g_9cb280 as in target). Remaining: first-block scheduling/regs: ours loads P into t5 (target v1) and target builds p[4] constant as 0x61310000|(6<<32) sharing li t7,6 with p[5], then |lo, |hi<<37, |0x2000<<48. Tried p[4] = lo | 0x661310000L | (hi<<37) | 0x2000000000000000L: same OR chain as target but frame shrank 0x60->0x50 (84.0%). Next: keep volatile reload, try that split constant with p[5]=6 via a long local shared with the constant, or reorder p[4]/p[5] statements. */
#include "symbols.h"

#define P g_1c0a480
#define Q64(o) (*(long long *)((char *)P + (o)))
#define W(o) (*(int *)((char *)P + (o)))

static inline int convY(unsigned int y)
{
    if (g_9cb280 != 0) {
        return ((int)(y - 32768) * 448 / 480 + 32768) & ~15;
    }
    return y;
}

/* FUN_0020b020 0x20B020, 976 bytes */
void FUN_0020b020(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9)
{
    long *p = (long *)P;
    long f;
    p[0] = 0x1000000000000004L;
    p[1] = 0xe;
    p[2] = 0;
    p[3] = 0x3f;
    {
        unsigned long lo = (unsigned)(a5 * 512 + 13440);
        unsigned long hi = (unsigned)(a5 * 4 + 16000);
        p[4] = lo | 0x2000000661310000L | (hi << 37);
    }
    p[5] = 6;
    f = g_9cb280 != 0;
    p = (long *)*(__int128 *volatile *)&P;
    p[6] = (f << 5) | (f << 6);
    p[7] = 0x14;
    p[8] = 5;
    p[9] = 8;
    p[10] = 0x60ab400000008001L;
    p[11] = 0x413413;
    P += 6;
    W(0) = a6 * 16 + 8;
    W(4) = a7 * 16 + 8;
    W(8) = 0;
    W(12) = 0;
    P += 1;
    W(0) = 128;
    W(4) = 128;
    W(8) = 128;
    W(12) = a4;
    P += 1;
    W(0) = a0 * 16 + 27648;
    W(4) = convY(a1 * 16 + 28928);
    W(8) = -1;
    W(12) = 0;
    P += 1;
    W(0) = (a6 + a8) * 16;
    W(4) = (a7 + a9) * 16;
    W(8) = 0;
    W(12) = 0;
    P += 1;
    W(0) = 128;
    W(4) = 128;
    W(8) = 128;
    W(12) = a4;
    P += 1;
    W(0) = (a0 + a2) * 16 + 27648;
    W(4) = convY((a1 + a3) * 16 + 28928);
    W(8) = -1;
    W(12) = 0;
    P += 1;
    g_1c0a068 += 1;
}
