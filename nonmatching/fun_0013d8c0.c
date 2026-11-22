/* NON-MATCHING best attempt: best 86.4%: k chain (else if <0 k=2 else 1) and case0 (t=FUN(); t+=g) now match; only case1/2 reg alloc differs: ours table addr in a0 and p[0x25b] reload before addu, target table addr v1, addu before reload, ori in v1. tried: v-temp int/uchar, n+= before/after |=, |= before tbl read (84.6%) */
#include "symbols.h"

/* FUN_0013d8c0 0x13D8C0, 352 bytes */
unsigned char FUN_0013d8c0(unsigned char *p, int n)
{
    int k;
    int m;
    int t;
    unsigned char v;
    if (!(*(int *)(p + 0x490) & 0x2000)) {
        k = 0;
    } else if (*(int *)(p + 0x1c) < 0) {
        k = 2;
    } else {
        k = 1;
    }
    switch (k) {
    case 0:
        t = FUN_0013df70();
        t += g_415c68;
        if (t < 0) t = 0;
        if (t >= 8) t = 7;
        p[0x25b] = t;
        m = 4;
        n += g_3dc750[t];
        break;
    case 1:
        t = FUN_0013e010();
        p[0x25b] = t;
        m = 2;
        v = g_3dc758[t];
        p[0x25b] |= 0x40;
        n += v;
        break;
    case 2:
        t = FUN_0013e010();
        p[0x25b] = t;
        m = 2;
        v = g_3dc760[t];
        p[0x25b] |= 0x80;
        n += v;
        break;
    }
    return *(unsigned char *)(n + (int)((float)m * rand_unitFloat()));
}
