/* NON-MATCHING best attempt: best 96.5%: (94.7->96.5) the inner xor branch written as 'return (ua & 2) ? (short)-c : c;' fixes the beqz/nop, negate-into-a2 and b-end-with-move tail. Left: (1) if(v) a=b gives beqz+nop (target bnezl v1; move a0,a1). Both 'a = v ? b : a' and 'a = !v ? a : b' give beqzl v1 move a1,a0: the select result is coalesced with b's register, not a's (96.4). (2) li t2,2 is scheduled after dsra32 r: putting t=2 before m=g_9b452c had no effect. (3) In the if, r=-c goes to a1 and v0 is used for lui g_9b4528 (target: r in v0, lui a1). Rule part broken: the select/copy coalescing picks the wrong partner (Coalesce, not colouring order), and (3) is colouring of the -c temp vs the hi-address temp (creation order). Try: opt_common_subs off, a separate pointer p = v ? b : a, permuter */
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
