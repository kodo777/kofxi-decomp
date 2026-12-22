#include "symbols.h"

#define P ((char *)g_1c0a480)
#define Q64(o) (*(long long *)(P + (o)))
#define W(o) (*(int *)(P + (o)))
#define ADV(n) (*(char **)&g_1c0a480 += (n))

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
    W(0) = 128;
    W(4) = 128;
    W(8) = 128;
    W(12) = a4;
    ADV(16);
    W(0) = a0 * 16 + 27648;
    W(4) = convY(a1 * 16 + 28928);
    W(8) = -1;
    W(12) = 0;
    ADV(16);
    W(0) = (a6 + a8) * 16;
    W(4) = (a7 + a9) * 16;
    W(8) = 0;
    W(12) = 0;
    ADV(16);
    W(0) = 128;
    W(4) = 128;
    W(8) = 128;
    W(12) = a4;
    ADV(16);
    W(0) = (a0 + a2) * 16 + 27648;
    W(4) = convY((a1 + a3) * 16 + 28928);
    W(8) = -1;
    W(12) = 0;
    ADV(16);
    g_1c0a068 += 1;
}
