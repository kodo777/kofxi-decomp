/* NON-MATCHING best attempt: best 79.1%: opt_foldconstants off (push/pop) + sibling 0x20B3F0 branch shape (int t = b*16+0x7100; ((t-0x8000)*448/480+0x8000)&~15), plain constants (no k5/k8 locals): both if/else bodies and the tail match except register names, 2 words short; left: header p[0..11] where target hoists 5/8/0x5353 and reloads g_1c0a458 (lw t5) after the g_9cb280 read, ours keeps p (CSE). Adding opt_common_subs off as well brings the reload back but hoists 6/0x14 too: 73.6% (common_subs off alone 68.5%). Next: keep foldconstants off, force the reload another way (separate block-scoped pointer, or W()/Q64() macros over g_1c0a458 as in 0x20B3F0) */
#include "symbols.h"

/* FUN_0020bbd0 0x20bbd0 */
#pragma push
#pragma opt_foldconstants off
void FUN_0020bbd0(int a, int b, int c)
{
    long *p = (long *)g_1c0a458;
    int y;
    long f;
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
    p[8] = 5;
    p[9] = 8;
    p[10] = 0x40ab400000008001L;
    p[11] = 0x5353;
    ((int *)p)[24] = 0;
    ((int *)g_1c0a458)[25] = 0;
    ((int *)g_1c0a458)[26] = 0;
    ((int *)g_1c0a458)[27] = 0;
    ((int *)g_1c0a458)[28] = a * 16 + 0x6c00;
    if (g_9cb280 != 0) {
        int t = b * 16 + 0x7100;
        y = ((t - 0x8000) * 448 / 480 + 0x8000) & ~15;
    } else {
        y = b * 16 + 0x7100;
    }
    ((int *)g_1c0a458)[29] = y;
    ((int *)g_1c0a458)[30] = 0xf0000000;
    ((int *)g_1c0a458)[31] = 0;
    ((int *)g_1c0a458)[32] = 512;
    ((int *)g_1c0a458)[33] = 512;
    ((int *)g_1c0a458)[34] = 0;
    ((int *)g_1c0a458)[35] = 0;
    ((int *)g_1c0a458)[36] = (a + 32) * 16 + 0x6c00;
    if (g_9cb280 != 0) {
        int t = (b + 32) * 16 + 0x7100;
        y = ((t - 0x8000) * 448 / 480 + 0x8000) & ~15;
    } else {
        y = (b + 32) * 16 + 0x7100;
    }
    ((int *)g_1c0a458)[37] = y;
    ((int *)g_1c0a458)[38] = 0xf0000000;
    ((int *)g_1c0a458)[39] = 0;
    g_1c0a458 += 0xa0;
}
#pragma pop
