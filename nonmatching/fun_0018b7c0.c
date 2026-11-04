/* NON-MATCHING best attempt: best 99.4%: struct-pass retry (5 checks): 'unsigned char r;' left uninitialised (was r = s, which added andi 0xff) fixed the daddiu li's and the tail; only diff left: in the g_92f35a == 0 branch the two bases swap registers (target a1 = g_9bdc9d member base, v0 = g_9bdb51/b01 base; ours the reverse). Tried p = g_9bdc9d + off form (as matched 0x18B5F0), g_sides[s].member[b01 & 0xf].m01, separate b temp first. Permuter candidate (register-only) */
#include "symbols.h"

extern unsigned char g_9bdc9d[];
extern unsigned char g_9bdb51[];
extern unsigned char g_9bdb54[];
extern struct { unsigned v : 24; unsigned pad : 8; } D_364120[];

/* FUN_0018b7c0 0x18B7C0, 592 bytes */
unsigned char FUN_0018b7c0(int s)
{
    unsigned char *p;
    long long a;
    unsigned long long v;
    unsigned char idx;
    unsigned char r;

    if (g_92f35a == 0) {
        int b = (g_9bdb51[s * 0x248] & 0xf) << 5;
        p = g_9bdc9d + s * 0x248;
        idx = p[b];
    } else {
        idx = g_9bdc9d[s * 0x248];
    }
    {
        unsigned char *q = (unsigned char *)&g_sides[s] + 0x14d;
        a = 0;
        a |= *(int *)&D_364120[q[0]];
        a |= *(int *)&D_364120[q[0x20]];
        a |= *(int *)&D_364120[q[0x40]];
    }
    if (idx == 33) r = 11;
    else if (idx == 34) r = 12;
    else if (idx == 35) r = 13;
    else if (idx == 36) r = 14;
    else if (idx == 37) r = 15;
    else if (idx == 38) r = 16;
    else if (idx == 39) r = 17;
    else {
        v = (unsigned long long)a << 40 >> 40;
        if (v == 1) r = 0;
        else if (v == 2) r = 1;
        else if (v == 4) r = 2;
        else if (v == 8) r = 3;
        else if (v == 0x10) r = 4;
        else if (v == 0x20) r = 5;
        else if (v == 0x40) r = 6;
        else if (v == 0x80) r = 7;
        else if (v == 0x100) r = 8;
        else if (v == 0x200) r = 9;
        else if (v == 0x400) r = 10;
        else if ((a & (int)0xff000000) == (int)0xc0000000) r = 18;
        else if ((a & (int)0xff000000) == 0x40000000) r = 19;
        else if ((a & (int)0xff000000) == (int)0x80000000) r = 20;
    }
    g_9bdb54[s * 0x248] = r;
    return g_9bdb54[s * 0x248];
}
