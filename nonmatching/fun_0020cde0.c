/* NON-MATCHING best attempt: best 76.6%: GS sprite packet builder; a1/a3 (v/h) register assignment swapped vs target, ours 8 bytes short (missing extra g_1c0a458 pointer reloads/frame size 0x60 vs 0x70); tried declaration order, branch assignment order, long long s */
#include "symbols.h"

/* FUN_0020cde0 0x20CDE0, 592 bytes */
void FUN_0020cde0(int a)
{
    int x, y, u, h, v, w;
    long long *p;
    long long s;

    if (a == 0) {
        x = g_39a870;
        y = g_39a872;
        u = 0;
        w = 88;
        h = 32;
        v = 0;
    } else {
        x = g_39a874;
        y = g_39a876;
        v = 32;
        u = 0;
        h = v;
        w = 88;
    }
    p = (long long *)g_1c0a458;
    p[0] = 0x1000000000000004LL;
    p[1] = 14;
    p[2] = 0;
    p[3] = 63;
    p[4] = 0x2007D00DDD313480LL;
    p[5] = 6;
    p = (long long *)g_1c0a458;
    s = g_9cb280 != 0;
    p[6] = (s << 5) | (s << 6);
    p[7] = 20;
    p[8] = 5;
    p[9] = 8;
    p[10] = 0x40AB400000008001LL;
    p[11] = 0x5353;
    ((int *)g_1c0a458)[24] = u * 16;
    ((int *)g_1c0a458)[25] = v * 16;
    ((int *)g_1c0a458)[26] = 0;
    ((int *)g_1c0a458)[27] = 0;
    ((int *)g_1c0a458)[28] = x * 16 + 0x6c00;
    ((int *)g_1c0a458)[29] = y * 16 + 0x7200;
    ((int *)g_1c0a458)[30] = -22477;
    ((int *)g_1c0a458)[31] = 0;
    ((int *)g_1c0a458)[32] = (u + w) * 16;
    ((int *)g_1c0a458)[33] = (v + h) * 16;
    ((int *)g_1c0a458)[34] = 0;
    ((int *)g_1c0a458)[35] = 0;
    ((int *)g_1c0a458)[36] = (x + w) * 16 + 0x6c00;
    ((int *)g_1c0a458)[37] = (y + h) * 16 + 0x7200;
    ((int *)g_1c0a458)[38] = -22477;
    ((int *)g_1c0a458)[39] = 0;
    g_1c0a458 += 0xa0;
}
