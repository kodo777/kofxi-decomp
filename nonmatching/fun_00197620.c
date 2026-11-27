/* NON-MATCHING best attempt: best 94.7%: (89.8->94.7) tail: r=c as the FIRST statement (before m=g_9b452c; t=2) and r=-c first in the if (not r=-r) fixed most of the g_cam scheduling. Left: inner if(ua&2) c=-c; return c gives beqzl to end (target beqz/nop, negate into a2, b end with move v0,a2 in delay); wrapping tail in else{} with one return c was worse (87.7); if(v) a=b gives beqz+nop (target bnezl v1 move a0,a1); li t2,2 after dsra32 r; in the if, r=-c goes to a1 + lui v0 for g_9b4528 (target r in v0, lui a1). m,r,t order in the if was worse (93.6). Try: t before m, opt_common_subs off, permuter */
#include "symbols.h"
#include "camera.h"

/* FUN_00197620 0x197620, 656 bytes */
short FUN_00197620(short *a, short *b, short c)
{
    int fa, fb;
    unsigned char ua, ub;
    short pa, pb;
    int v, t;
    unsigned int m;
    short r;

    fa = *(unsigned char *)((char *)a + 140) & 2;
    if (fa) {
        pa = *a + (float)*(short *)((char *)a + 848) * *(float *)((char *)a + 144);
    } else {
        pa = *a - (float)*(short *)((char *)a + 848) * *(float *)((char *)a + 144);
    }
    fb = *(unsigned char *)((char *)b + 140) & 2;
    if (fb) {
        pb = *b + (float)*(short *)((char *)b + 848) * *(float *)((char *)b + 144);
    } else {
        pb = *b - (float)*(short *)((char *)b + 848) * *(float *)((char *)b + 144);
    }
    if (pa < pb) {
        return -c;
    }
    if (pa > pb) {
        return c;
    }
    ua = fa;
    ub = fb;
    if (ua ^ ub) {
        if (ua & 2) {
            c = -c;
        }
        return c;
    }
    v = (*(unsigned int *)((char *)a + 220) & 0xc) >> 2;
    if (v) {
        a = b;
    }
    r = c;
    m = g_9b452c;
    t = 2;
    if (*a < (g_cam.viewRight - g_cam.viewLeft) / 2) {
        r = -c;
        m = g_9b4528;
        t = 0;
    }
    if ((*(unsigned char *)((char *)a + 140) ^ t) & 2) {
        r = -r;
    }
    if (v == ((m & 0xc) >> 2)) {
        return r;
    }
    return -r;
}
