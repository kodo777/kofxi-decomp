/* NON-MATCHING best attempt: best 94.8%: switch layout (case1, default/2, case3 in source order) now matches; remaining diff is post-call scheduling (target lui/move v0,0/mtc1/addiu a1 order) and missing loop-exit nop before the i>=4 test; tried if-chain, sum init placement, store order */
#include "symbols.h"

extern float rand_unitFloat(void);
extern unsigned char g_3dc970[];

/* FUN_0013e340 0x13E340, 256 bytes */
int FUN_0013e340(unsigned char *p)
{
    int w[4];
    int sum;
    int i;
    int r;
    int *q;

    int t = g_3dc970[p[0x204]];
    switch (t) {
    case 1:
        w[1] = 86; w[0] = 40; w[3] = 90; w[2] = 40;
        break;
    default:
    case 2:
        w[0] = 64; w[1] = 64; w[2] = 64; w[3] = 64;
        break;
    case 3:
        w[0] = 72; w[2] = 72; w[1] = 56; w[3] = 56;
        break;
    }
    sum = 0;
    r = (int)(256.0f * rand_unitFloat());
    q = w;
    for (i = 0; i < 4; i++, q++) {
        sum += *q;
        if (sum >= r) break;
    }
    if (i >= 4) i = 3;
    return i;
}
