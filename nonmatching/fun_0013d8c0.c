/* NON-MATCHING best attempt: best 94.8%: case1/2 as q=&g_3dc758[t]; p[0x25b]=t; m=2; p[0x25b]|=0x40; n+=*q; (pointer to table elem before the store: 86.4->94.8). Only diff left: target loads *q (lbu v0,0(v0)) between the p[0x25b] reload and ori, ours loads it after the sb, swapping v0/v1. Next lever: v=*q right after the p[0x25b] reload or before |= (v=*q; p[0x25b]|=..; n+=v), or n+=*q before |=. tried: v=tbl[t] before store (87.2), opt_propagation off (no effect, 86.4) */
#include "symbols.h"

/* com_pickClassScript 0x13D8C0, 352 bytes */
unsigned char com_pickClassScript(unsigned char *p, int n)
{
    int k;
    int m;
    int t;
    unsigned char *q;
    if (!(*(int *)(p + 0x490) & 0x2000)) {
        k = 0;
    } else if (*(int *)(p + 0x1c) < 0) {
        k = 2;
    } else {
        k = 1;
    }
    switch (k) {
    case 0:
        t = com_rollGroundScriptClass();
        t += g_415c68;
        if (t < 0) t = 0;
        if (t >= 8) t = 7;
        p[0x25b] = t;
        m = 4;
        n += g_3dc750[t];
        break;
    case 1:
        t = com_rollAirScriptClass();
        q = &g_3dc758[t];
        p[0x25b] = t;
        m = 2;
        p[0x25b] |= 0x40;
        n += *q;
        break;
    case 2:
        t = com_rollAirScriptClass();
        q = &g_3dc760[t];
        p[0x25b] = t;
        m = 2;
        p[0x25b] |= 0x80;
        n += *q;
        break;
    }
    return *(unsigned char *)(n + (int)((float)m * rand_unitFloat()));
}
