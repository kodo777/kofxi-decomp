/* NON-MATCHING best attempt: no new gain: ua/ub vs fa/fb direct, != comparisons and xor-ne0 forms stay 96.5% or worse; branch-likely/beqz and -c/lui ordering remain. */
/* NON-MATCHING best attempt: best 96.5%: parked retry 2026-12-15 (6 attempts, no gain): 'if (v != 0)', unsigned v, opt_common_subs off (90.2), m=g_9b4528 before r=-c in the if (95.3), 'r = -r' in the if (copy-propagated to -c, identical 96.5), full if/else for r/m/t (89.4). colorsolve: the -c temps n105/n106 must colour before the late codegen lui n126 (hi g_9b4528); no cost change up to 4096 fixes it, so only creation order (a value for the g_9b4528 address created before -c) can. bnezl v1/move a0,a1 still beqz+nop. Left for permuter. */
#include "symbols.h"
#include "camera.h"

/* FUN_00197620 0x197620, 656 bytes */short FUN_00197620(short *a, short *b, short c)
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
        return (ua & 2) ? (short)-c : c;
    }
    v = (*(unsigned int *)((char *)a + 220) & 0xc) >> 2;
    if (v) {
        a = b;
    }
    r = c;
    t = 2;
    m = g_9b452c;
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
