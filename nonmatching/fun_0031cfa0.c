/* NON-MATCHING best attempt: best 95.0% (was 71.8%), same size, all registers right: only the schedule of the loop-head block 0x158-0x1bc differs (target: lh r[i].x right after the first sll and before the base lw; lh h before the last sll; lui g_9cb280 after x is added; py lh between sra and dsll32; ours has all these later or earlier). What gave the gain: the FUN_00316370/FUN_0031d8f0 form (non-volatile g_1dc0370, long *d header, volatile reload, bp bumps, g_700000c0 pair before g_70000190 pair), e->r[i] indexing instead of a hand iterator, i declared before e, p3 assigned before p2, loop locals in descending target register order, u = r[0] read before v = r[1] and y1 after both. Loop-head statement orders by explain: r,x,h,y,k = 22 words and wrong idx/base registers; r,h,k,x,y = 38; x,r,h,y,k = 28; r,x,h,k,y (saved) = registers right, 95.0%. No effect: px local, short ox/oy locals, short[3] table type. Untried: x1 = x + k after y, short h, e->h read twice, non-volatile g_9cb280, permuter on that block */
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
