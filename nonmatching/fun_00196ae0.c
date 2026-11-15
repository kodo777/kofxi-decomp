/* NON-MATCHING best attempt: best 94.5%: logic matches; remaining diffs are register allocation (target keeps t/u temps in t0/t1, ours a1/a4) and branch layout of slt (bnezl then-first vs ours beqzl); tried locals t/u/s, early-return, s>d vs d<s, (int) cast on unsigned char byte for signed cvt */
#include "symbols.h"

typedef struct {
    char pad0[7];
    unsigned char b7;
    unsigned char b8;
} Inp;

extern short *g_9bd0c0;
extern short *g_9bd140;
extern unsigned char g_9bd0e8;
extern unsigned char g_9bd168;
extern float g_9bd0d8;
extern float g_9bd0d0;
extern float g_9bd158;
extern float g_9bd150;
extern float g_9bd088;
extern float g_9bd108;
extern float g_9bd080;
extern float g_9bd100;
extern short g_9bd0a8;
extern short g_9bd0a0;
extern short g_9bd128;
extern short g_9bd120;
extern short g_9bd0b8;
extern short g_9bd0b0;
extern short g_9bd138;
extern short g_9bd130;
extern short g_9bd098;
extern short g_9bd090;
extern short g_9bd118;
extern short g_9bd110;
extern short g_9bd190;
extern float math_fabsf(float x);

/* FUN_00196ae0 0x196AE0, 1072 bytes */
int FUN_00196ae0(short *a, short *b, short c)
{
    short t, u, d, e, s;
    if (c > 0) return -1;

    t = g_9bd0c0[0];
    g_9bd0b8 = t;
    g_9bd0a8 = b[0];
    if (!(g_9bd0e8 & 2)) g_9bd0a8 = -g_9bd0a8;
    g_9bd088 = g_9bd0a8 * g_9bd0d8;
    g_9bd0b8 = t + (short)g_9bd088;
    u = g_9bd140[0];
    g_9bd138 = u;
    g_9bd128 = a[0];
    if (!(g_9bd168 & 2)) g_9bd128 = -g_9bd128;
    g_9bd108 = g_9bd128 * g_9bd158;
    g_9bd138 = u + (short)g_9bd108;
    d = math_fabsf(g_9bd0b8 - g_9bd138);
    if (d < 0) d = -d;
    g_9bd088 = (int)((Inp *)b)->b7 *g_9bd0d8;
    g_9bd098 = g_9bd088;
    g_9bd108 = (int)((Inp *)a)->b7 *g_9bd158;
    g_9bd118 = g_9bd108;
    s = g_9bd098 + g_9bd118;
    if (s > d) {
        g_9bd190 = s - d;
        t = g_9bd0c0[1];
        g_9bd0b0 = t;
        g_9bd0a0 = b[1];
        if (!(g_9bd0e8 & 1)) g_9bd0a0 = -g_9bd0a0;
        g_9bd080 = g_9bd0a0 * g_9bd0d0;
        g_9bd0b0 = t + (short)g_9bd080;
        u = g_9bd140[1];
        g_9bd130 = u;
        g_9bd120 = a[1];
        if (!(g_9bd168 & 1)) g_9bd120 = -g_9bd120;
        g_9bd100 = g_9bd120 * g_9bd150;
        g_9bd130 = u + (short)g_9bd100;
        e = g_9bd0b0 - g_9bd130;
        if (e < 0) e = -e;
        g_9bd080 = (int)((Inp *)b)->b8 *g_9bd0d0;
        g_9bd090 = g_9bd080;
        g_9bd100 = (int)((Inp *)a)->b8 *g_9bd150;
        g_9bd110 = g_9bd100;
        s = g_9bd090 + g_9bd110;
        if (s > e) return 0;
        return -1;
    }
    return -1;
}
