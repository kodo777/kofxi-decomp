/* NON-MATCHING best attempt: best 82.9%: logic and size match (644 bytes); only register allocation differs (target keeps flag bits in t1/a3, temps v0/v1; ours v0/a4,a3). Tried local declaration order, unsigned char flags, unsigned globals */
#include "symbols.h"
#include "camera.h"

/* FUN_00197620 0x197620, 656 bytes */
short FUN_00197620(short *a, short *b, short c)
{
    int fa, fb;
    short pa, pb;
    int v, t;
    unsigned int m;
    short r;
    short *p;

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
    if ((fa & 0xff) ^ (fb & 0xff)) {
        if (fa & 2) {
            c = -c;
        }
        return c;
    }
    v = (*(unsigned int *)((char *)a + 220) & 0xc) >> 2;
    p = a;
    if (v != 0) {
        p = b;
    }
    m = g_9b452c;
    t = 2;
    r = c;
    if (*p < (g_cam.cullRight - g_cam.cullLeft) / 2) {
        m = g_9b4528;
        t = 0;
        r = -r;
    }
    if ((*(unsigned char *)((char *)p + 140) ^ t) & 2) {
        r = -r;
    }
    if (v != ((m & 0xc) >> 2)) {
        return -r;
    }
    return r;
}
