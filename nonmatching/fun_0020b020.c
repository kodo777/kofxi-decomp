/* NON-MATCHING best attempt: best 85.0%: first block rewritten like matched sibling 0x20D130 (long *p = (long *)g_1c0a480; p[0..11] with 64-bit literals 0x1000000000000004L, lo|0x2000000661310000L|(hi<<37), 0x60ab400000008001L) 83.6->85.0% (956 vs 968 bytes). Still missing: target reloads g_1c0a480 (lw t5) right after the volatile lbu g_9cb280 and stores 0x30..0x58 via t5. Tried, no reload: re-assigning p = (long *)P after the flag read (CSE'd), second half as a static inline setMode() (identical code), a long long *q local for the first 6 dwords (identical). Long long/long stores never make CW reload P; only int stores do. Next: find what kills P between sd 0x28 and 0x30 (maybe an int/pointer-typed store or a second packet pointer global), or keep the flag as a char local before the first block. Skipped the optsweep no_branch_likely hint: target uses beqzl. */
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
    p = (long *)P;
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
