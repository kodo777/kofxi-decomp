/* NON-MATCHING best attempt: best 97.1%: instruction sequence identical, only register allocation differs (ours d=a2, base=a3 vs target base=a2, d=t1, lim=t0, sid=t2). Tried: hoisting side[3] load, unsigned sid, decl order of d, moving d load after side calc (worse 94.9%). */
#include "symbols.h"

/* FUN_001877a0 0x1877A0, 272 bytes */
void FUN_001877a0(char *p)
{
    short *m;
    char *side;
    unsigned t;
    unsigned v;
    short lim;
    unsigned sid;
    short d;

    v = *(unsigned *)(p + 0xdc);
    d = *(short *)(p + 0x4b0);
    t = (v & 0x30) >> 4;
    side = (char *)g_sides + ((v & 0xc) >> 2) * 0x248;
    m = (short *)(side + t * 0x20 + 0x14c);
    sid = *(unsigned char *)(side + 3);
    *(short *)(p + 0x4b0) = 0;
    lim = m[4];
    if (lim < 0) {
        m[5] = -1;
        return;
    }
    if (*(unsigned char *)(p + 0x4f0) & 0x80) {
        m[5] = lim;
        return;
    }
    if (g_1d4d918 & 0x10100) {
        m[5] = lim;
        return;
    }
    if (sid == t && d != 0) {
        m[5] = m[5] + d;
        lim = m[4];
        if (!(m[5] > lim)) m[5] = lim;
        if (m[5] > 0x70) m[5] = 0x70;
        if (m[5] < 0) m[5] = -1;
    }
}
