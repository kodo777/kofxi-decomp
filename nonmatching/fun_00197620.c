/* NON-MATCHING best attempt: best 89.8%: (82.9->89.8) int fa,fb + unsigned char ua=fa,ub=fb with if(ua^ub)/if(ua&2) fixed the flag regs t1/a3 and xor; reusing param a (if(v) a=b) and if(v==..) return r; return -r fixed tail (bnel). Left: if(v) a=b gives beqz+nop (target bnezl v1 move a0,a1; ternary was worse); inner c=-c;return c gives beqzl (target beqz/nop, move in b delay); tail block schedules g_cam loads before g_9b452c/r=c (target: lui 9b452c, r=c sext, lw, li t2, lh *a, then g_cam); rewriting compare as g_cam.../2 > *a was worse. Try r=-c directly in the if, or c in place of r */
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
    m = g_9b452c;
    t = 2;
    r = c;
    if (*a < (g_cam.viewRight - g_cam.viewLeft) / 2) {
        m = g_9b4528;
        t = 0;
        r = -r;
    }
    if ((*(unsigned char *)((char *)a + 140) ^ t) & 2) {
        r = -r;
    }
    if (v == ((m & 0xc) >> 2)) {
        return r;
    }
    return -r;
}
