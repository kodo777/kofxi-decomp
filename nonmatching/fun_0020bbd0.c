/* NON-MATCHING best attempt: best 74.8%: target hoists consts (5,8,0x5353) and reloads g_1c0a458 per store; scheduling/reg alloc differs; tried reload ptr, branch swap, volatile g_9cb280, const locals */
#include "symbols.h"

/* FUN_0020bbd0 0x20bbd0 */
void FUN_0020bbd0(int a, int b, int c)
{
    long *p = (long *)g_1c0a458;
    int t;
    long f;
    long k5 = 5, k8 = 8, ks = 0x5353;
    p[0] = 0x1000000000000004L;
    p[1] = 0xe;
    p[2] = 0;
    p[3] = 0x3f;
    p[4] = 0x2007d00d55310000L | (unsigned int)(c * 8 + 0x3480);
    p[5] = 6;
    p = (long *)g_1c0a458;
    f = g_9cb280 != 0;
    p[6] = f << 5 | f << 6;
    p[7] = 0x14;
    p[8] = k5;
    p[9] = k8;
    p[10] = 0x40ab400000008001L;
    p[11] = ks;
    ((int *)p)[24] = 0;
    ((int *)g_1c0a458)[25] = 0;
    ((int *)g_1c0a458)[26] = 0;
    ((int *)g_1c0a458)[27] = 0;
    ((int *)g_1c0a458)[28] = a * 16 + 0x6c00;
    if (g_9cb280 != 0) {
        t = b * 16 + 0x7100 - 0x8000;
        t = ((t * 448) / 480 + 0x7fff + 1) & ~15;
    } else {
        t = b * 16 + 0x7100;
    }
    ((int *)g_1c0a458)[29] = t;
    ((int *)g_1c0a458)[30] = 0xf0000000;
    ((int *)g_1c0a458)[31] = 0;
    ((int *)g_1c0a458)[32] = 512;
    ((int *)g_1c0a458)[33] = 512;
    ((int *)g_1c0a458)[34] = 0;
    ((int *)g_1c0a458)[35] = 0;
    ((int *)g_1c0a458)[36] = (a + 32) * 16 + 0x6c00;
    if (g_9cb280 != 0) {
        t = (b + 32) * 16 + 0x7100 - 0x8000;
        t = ((t * 448) / 480 + 0x7fff + 1) & ~15;
    } else {
        t = (b + 32) * 16 + 0x7100;
    }
    ((int *)g_1c0a458)[37] = t;
    ((int *)g_1c0a458)[38] = 0xf0000000;
    ((int *)g_1c0a458)[39] = 0;
    g_1c0a458 += 0xa0;
}
