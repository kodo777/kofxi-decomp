#include "symbols.h"

#define P ((long long *)g_1c0a458)
#define W ((int *)g_1c0a458)

/* FUN_0020bbd0 0x20bbd0 */
#pragma push
#pragma opt_foldconstants off
void FUN_0020bbd0(int a, int b, int c)
{
    long long t;
    int y;
    P[0] = 0x1000000000000004LL;
    P[1] = 14;
    P[2] = 0;
    P[3] = 63;
    P[4] = 0x2007D00D55310000LL | (unsigned int)(c * 8 + 0x3480);
    P[5] = 6;
    t = g_9cb280 ? 1 : 0;
    P[6] = (t << 5) | (t << 6);
    P[7] = 20;
    P[8] = 5;
    P[9] = 8;
    P[10] = 0x40AB400000008001LL;
    P[11] = 0x5353;
    W[24] = 0;
    W[25] = 0;
    W[26] = 0;
    W[27] = 0;
    W[28] = a * 16 + 0x6C00;
    if (g_9cb280 != 0) {
        int u = b * 16 + 0x7100;
        y = ((u - 0x8000) * 448 / 480 + 0x8000) & ~15;
    } else {
        y = b * 16 + 0x7100;
    }
    W[29] = y;
    W[30] = 0xF0000000;
    W[31] = 0;
    W[32] = 512;
    W[33] = 512;
    W[34] = 0;
    W[35] = 0;
    W[36] = (a + 32) * 16 + 0x6C00;
    if (g_9cb280 != 0) {
        int u = (b + 32) * 16 + 0x7100;
        y = ((u - 0x8000) * 448 / 480 + 0x8000) & ~15;
    } else {
        y = (b + 32) * 16 + 0x7100;
    }
    W[37] = y;
    W[38] = 0xF0000000;
    W[39] = 0;
    g_1c0a458 = g_1c0a458 + 160;
}
#pragma pop
