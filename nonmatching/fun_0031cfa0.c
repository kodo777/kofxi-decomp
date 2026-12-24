/* NON-MATCHING best attempt: best 95.0% (no gain, src unchanged): only the loop-head block 0x158-0x1bc differs (schedule of lh r[i].x / lui g_9cb280 / e->y chain, and the temps that follow from it). Tested by explain --src this time: same code as the saved attempt: x1 = x + k after y (inside the head block), short h, non-volatile g_9cb280 read. Worse (more words differ): x1 in the tail after r[0]/r[1]; idx in a local with x before r; r,x,y,h,k (also with an R31cf *q = &e->r[i]); x and y raw loads first, then r, then += the (short)(>>16) parts. Written but NOT run (tool-call limit), build/scratch/cfa0_w1..w9.c over cfa0_base.c, run each with fn.py explain 0x31cfa0 --src FILE: w1 x = r.x; x += e.x split after r; w2 the same split with x = r.x before r; w3 x1 before y; w4 k from e->h directly, then h; w5 q pointer in saved order; w6 float s local read early; w7 y0 separate from y with a ternary; w8 x,h,k,x1 then r,y; w9 r as char * + idx * 6. Also untried: permuter on that block */
#define g_1dc0370 g_1dc0370_symbols_h
#include "symbols.h"
#include "ee_hw.h"
#undef g_1dc0370
extern int *g_1dc0370;   /* not volatile here, as in FUN_00316370 */
void FUN_001017f0(void *li, void *image);   /* sceGsExecLoadImage */
int FUN_00101150(int mode, int timeout);    /* sceGsSyncPath */

typedef struct {
    unsigned short idx;
    short x, y;
    float s;
} R31cf;
typedef struct {
    int pad0[3];
    int x, y;
    int pad14[7];
    short h;
    short pad32[5];
    R31cf r[1];
} E31cf;
typedef struct { int pad[4]; E31cf *e; } M31cf;
typedef struct { char *base; unsigned int n; M31cf *m; } A31cf;

/* FUN_0031cfa0 0x31CFA0, 1520 bytes */
void FUN_0031cfa0(void *arg)
{
    A31cf *a = (A31cf *)arg;
    char *gb = (char *)&g_9bd500;
    unsigned int i;
    E31cf *e = a->m->e;
    char *base = a->base;
    char *p2, *p3;
    long *d;
    int *t;

    p3 = base + *(int *)(base + 12);
    p2 = base + *(int *)(base + 8);
    if (p2 != (char *)g_1da4780) {
        FUN_001014c8(g_70000000, 16000, 1, 2, 0, 0, 8, 2);
        FUN_0010cee0(0);
        FUN_001017f0(g_70000000, p2);
        FUN_00101150(0, 0);
        g_1da4780 = (int)p2;
    }
    if (p3 + 0x40000 != (char *)g_1da4790) {
        FUN_001014c8(g_70000060, 13440, 16, 20, 0, 0, 1024, 512);
        FUN_0010cee0(0);
        FUN_001017f0(g_70000060, p3 + 0x40000);
        FUN_00101150(0, 0);
        g_1da4790 = (unsigned short *)(p3 + 0x40000);
        g_1da4794 = 0;
        g_1da4798 = 0;
        g_1da479c = 0;
    }
    for (i = 0; i < a->n; i++) {
        int v, u, u1, k, v1, y;
        short *r;
        int x, h, x1, y1;
        r = (*(short (**)[3])(gb + 12))[e->r[i].idx];
        x = e->r[i].x + (short)(e->x >> 16);
        h = e->h;
        k = (int)(h * e->r[i].s);
        y = e->r[i].y + (short)(e->y >> 16);
        x1 = x + k;
        if (g_9cb280)
            y = (y * 448) / 480;
        else
            y -= 16;
        u = r[0];
        v = r[1];
        y1 = y + k;
        u1 = u + (short)h;
        v1 = v + (short)h;
        if (v1 > 512) {
            if (v < 512) {
                y += 512 - v;
                v = 512;
            }
            g_1dc0370 = (int *)g_700000d0;
            d = (long *)g_1dc0370;
            d[0] = 0x1000000000000004L;
            d[1] = 0xe;
            d[2] = 0;
            d[3] = 0x3f;
            d[4] = 0x2017d00e69443480L;
            d[5] = 6;
            d[6] = 0;
            d[7] = 0x14;
            d[8] = 5;
            d[9] = 8;
            d[10] = 0x60ab400000008001L;
            d[11] = 0x513513;
            t = *(int *volatile *)&g_1dc0370;
            g_1dc0370 = t + 24;
            t[24] = u * 16 + 8;
            g_1dc0370[1] = (v - 512) * 16 + 8;
            g_1dc0370[2] = 0;
            g_1dc0370[3] = 0;
            t = g_1dc0370;
            g_1dc0370 = t + 4;
            t[4] = 128;
            g_1dc0370[1] = 128;
            g_1dc0370[2] = 128;
            g_1dc0370[3] = 128;
            t = g_1dc0370;
            g_1dc0370 = t + 4;
            t[4] = x * 16 + 0x6c00;
            g_1dc0370[1] = y * 16 + 0x7200;
            g_1dc0370[2] = -0x57cd;
            g_1dc0370[3] = 0;
            t = g_1dc0370;
            g_1dc0370 = t + 4;
            t[4] = u1 * 16;
            g_1dc0370[1] = (v1 - 512) * 16;
            g_1dc0370[2] = 0;
            g_1dc0370[3] = 0;
            t = g_1dc0370;
            g_1dc0370 = t + 4;
            t[4] = 128;
            g_1dc0370[1] = 128;
            g_1dc0370[2] = 128;
            g_1dc0370[3] = 128;
            t = g_1dc0370;
            g_1dc0370 = t + 4;
            t[4] = x1 * 16 + 0x6c00;
            g_1dc0370[1] = y1 * 16 + 0x7200;
            g_1dc0370[2] = -0x57cd;
            g_1dc0370[3] = 0;
            g_1dc0370 += 4;
            g_700000c0 = 0;
            *(int *)&g_700000c0 = 0x1000000c;
            g_70000190 = 0;
            *(int *)&g_70000190 = 0x70000000;
            FUN_0010cee0(0);
            FUN_00102810(g_9be688, &g_700000c0);
            while (EE_HW_R32(D2_CHCR) & 0x100)
                ;
        }
    }
}
