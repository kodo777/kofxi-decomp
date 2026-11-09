/* NON-MATCHING best attempt: best ~85.5%: switch ok; case1/2 schedule differs (target loads table byte before p[0x25b] reload; ours hoists p load / table addr in a0). tried v-temp, p[..] index, |= order, ternary k */
#include "symbols.h"

/* FUN_0013d8c0 0x13D8C0, 352 bytes */
unsigned char FUN_0013d8c0(unsigned char *p, int n)
{
    int k;
    int m;
    int t;
    int v;
    if (!(*(int *)(p + 0x490) & 0x2000)) {
        k = 0;
    } else {
        k = (*(int *)(p + 0x1c) >= 0) ? 1 : 2;
    }
    switch (k) {
    case 0:
        t = FUN_0013df70() + g_415c68;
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
