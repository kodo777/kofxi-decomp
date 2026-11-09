/* NON-MATCHING best attempt: best 95.2%: switch order cases 0,0x10,0x20,0x30,0x40 (0 returns) with T6 struct copy of g_35dba0 matches except ours keeps an extra sll v0,a2,1 at start of each case body (3x, +12 bytes); literal D_0035DBxx symbols differ by name only. Tried float v[6], if-chain, interleaved init order, v.r[idx][k] vs flat index */
#include "symbols.h"

typedef struct { float r[2][3]; } T6;

/* FUN_00137fc0 0x137FC0, 304 bytes */
void FUN_00137fc0(int *arg0)
{
    T6 v = *(T6 *)g_35dba0;
    unsigned char *p = (unsigned char *)arg0[4];
    int idx = p[0] & 1;
    int s = ((signed char *)p)[1];

    switch (s) {
    case 0:
        return;
    case 0x10:
        FUN_00323890(((int *)v.r)[idx * 3 + 0], 1, 0);
        p[1] = 0x40;
        break;
    case 0x20:
        FUN_00323890(((int *)v.r)[idx * 3 + 1], 1, 0);
        p[1] = 0x40;
        break;
    case 0x30:
        FUN_00323890(((int *)v.r)[idx * 3 + 2], 1, 0);
        p[1] = 0x40;
        break;
    case 0x40:
        break;
    }
}
