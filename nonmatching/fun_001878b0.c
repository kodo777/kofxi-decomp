/* NON-MATCHING best attempt: best 96.0%: instruction sequence identical, only register allocation differs (target v=a3,cnt=v1,q=a2,inc=a1,&g_sides=t0,idx=t1; ours v=v1,cnt=a3/a4,q=a5). Tried: local decl order, early-return form, split s/t temps, typed g_sides[].member access, load order */
#include "symbols.h"

/* FUN_001878b0 0x1878B0, 240 bytes */
void FUN_001878b0(unsigned char *p)
{
    unsigned int v;
    short *q;
    short *e;
    short inc;
    short cnt;

    if ((p[0x4F0] & 0x80) == 0 && (g_1d4d918 & 0x10100) == 0) {
        v = *(unsigned int *)(p + 0xDC);
        q = (short *)(p + 0x4A6);
        cnt = *(short *)(p + 0x4B2) - 1;
        inc = *(short *)(p + 0x4B6);
        *(short *)(p + 0x4B2) = cnt;
        e = (short *)&g_sides[(v & 0xC) >> 2].member[(v & 0x30) >> 4];
        if (cnt < 0) {
            q[6] = q[7];
            e[5] += inc;
            if (e[4] < e[5]) {
            } else {
                e[5] = e[4];
            }
            if (e[5] > 0x70) e[5] = 0x70;
            if (e[5] < 0) e[5] = -1;
        }
    }
}
