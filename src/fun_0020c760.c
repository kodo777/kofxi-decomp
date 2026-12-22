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

/* FUN_0020c760 0x20C760, 1008 bytes */
void FUN_0020c760(int a0, int a1, unsigned short a2)
{
    int w, x;
    long long f;
    if (a2 < 272) {
        x = a2 % 16;
        w = ((unsigned)a2 >> 4) + 4;
    } else if (a2 < 288) {
        x = a2 % 16;
        w = 31;
    } else {
        x = a2 % 16;
        w = 21;
    }
    Q64(0) = 4LL | (0x10000000LL << 32);
    Q64(8) = 14;
    Q64(16) = 0;
    Q64(24) = 63;
    Q64(32) = 0x61313480LL | (0x2007D006LL << 32);
    Q64(40) = 6;
    f = g_9cb280 ? 1 : 0;
    Q64(48) = (f << 5) | (f << 6);
    Q64(56) = 20;
    Q64(64) = 5;
    Q64(72) = 8;
    Q64(80) = 0x8001LL | (0x60AB4000LL << 32);
    Q64(88) = 0x413413;
    ADV(96);
    W(0) = x * 16 * 16 + 8;
    W(4) = w * 16 * 16 + 8;
    W(8) = 0;
    W(12) = 0;
    ADV(16);
    W(0) = 128;
    W(4) = 128;
    W(8) = 128;
    W(12) = 128;
    ADV(16);
    W(0) = a0 * 16 + 27648;
    W(4) = convY(a1 * 16 + 28928);
    W(8) = -1;
    W(12) = 0;
    ADV(16);
    W(0) = (x * 16 + 16) * 16;
    W(4) = (w * 16 + 16) * 16;
    W(8) = 0;
    W(12) = 0;
    ADV(16);
    W(0) = 128;
    W(4) = 128;
    W(8) = 128;
    W(12) = 128;
    ADV(16);
    W(0) = (a0 + 16) * 16 + 27648;
    W(4) = convY((a1 + 16) * 16 + 28928);
    W(8) = -1;
    W(12) = 0;
    ADV(16);
}
