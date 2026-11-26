/* NON-MATCHING best attempt: best 65.3% (this pass 64.8%, 3 attempts): group B; no-op levers this pass (output byte-identical to the seed): p2/p3 declared before e and assigned after base, h local moved after x/y with d=(int)(*(short*)(e+48)*f) inline, separate k=idx*6 temp for r. Target loop head starts lhu idx(s0+60)/lwc1/lq gb/lw e+12 before lh e+48, ours starts with lh e+48 whatever the source order (scheduler critical path). Untried: s0=e+i*12 indexed loop instead of hand pointer (attempt hit a C89 decl error), volatile reads to pin load order at loop head; target reuses -22477 reg (move a2,t2) and 0x10000000 for 0x1000000c tag */
/* NON-MATCHING best attempt: best 65.3%: group B GS packet writer; frame 0x1d0 vs 0x1c0, s/a reg allocation (s1/s2 swapped), per-store g_1dc0370 reload/hoist differs, sp spill of &g_9bd500 placed differently; tried gb char* base local */
#include "symbols.h"

extern void FUN_001017f0();
extern void FUN_00101150();

typedef struct { long long v[12]; } PK;

/* FUN_0031c9d0 0x31C9D0, 1488 bytes */
void FUN_0031c9d0(int *a)
{
    char *gb = (char *)&g_9bd500;
    char *p2;
    char *p3;
    char *e = *(char **)(*(char **)(a + 2) + 16);
    char *base = *(char **)a;
    unsigned int i;
    char *s0;
    p2 = base + *(int *)(base + 8);
    p3 = base + *(int *)(base + 12);
    if (p2 != (char *)g_1da4780) {
        FUN_001014c8(g_70000000, 16000, 1, 2, 0, 0, 8, 2);
        FUN_0010cee0(0);
        FUN_001017f0(g_70000000, p2);
        FUN_00101150(0, 0);
        g_1da4780 = (int)p2;
    }
    if (p3 != (char *)g_1da4790) {
        FUN_001014c8(g_70000060, 13440, 16, 20, 0, 0, 1024, 512);
        FUN_0010cee0(0);
        FUN_001017f0(g_70000060, p3);
        FUN_00101150(0, 0);
        g_1da4790 = (unsigned short *)p3;
        g_1da4794 = 0;
        g_1da4798 = 0;
        g_1da479c = 0;
    }
    for (i = 0, s0 = e; i < (unsigned int)a[1]; i++, s0 += 12) {
        int k = *(unsigned short *)(s0 + 60) * 6;
        short *r = (short *)(*(char **)(gb + 12) + k);
        int d = (int)(*(short *)(e + 48) * *(float *)(s0 + 68));
        int x = *(short *)(s0 + 62) + (short)(*(int *)(e + 12) >> 16);
        int y = *(short *)(s0 + 64) + (short)(*(int *)(e + 16) >> 16);
        int x1 = x + d;
        int y2, v, w;
        int h = *(short *)(e + 48);
        if (g_9cb280)
            y = (y * 448) / 480;
        else
            y -= 16;
        y2 = y + d;
        v = r[1] + (short)h;
        w = r[0] + (short)h;
        if (r[1] < 512) {
            int *q;
            PK *pk;
            if (v > 512) {
                y2 -= v - 512;
                v = 512;
            }
            pk = (PK *)g_700000d0;
            g_1dc0370 = (int *)pk;
            pk->v[0] = 4LL | (0x10000000LL << 32);
            pk->v[1] = 14;
            pk->v[2] = 0;
            pk->v[3] = 63;
            pk->v[4] = 0x69443480LL | (0x2017d00eLL << 32);
            pk->v[5] = 6;
            pk->v[6] = 0;
            pk->v[7] = 20;
            pk->v[8] = 5;
            pk->v[9] = 8;
            pk->v[10] = 0x8001LL | (0x60ab4000LL << 32);
            pk->v[11] = 0x513513LL;
            q = g_1dc0370; g_1dc0370 = q + 24; q[24] = r[0] * 16 + 8;
            g_1dc0370[1] = r[1] * 16 + 8;
            g_1dc0370[2] = 0;
            g_1dc0370[3] = 0;
            q = g_1dc0370; g_1dc0370 = q + 4; q[4] = 128;
            g_1dc0370[1] = 128;
            g_1dc0370[2] = 128;
            g_1dc0370[3] = 128;
            q = g_1dc0370; g_1dc0370 = q + 4; q[4] = x * 16 + 27648;
            g_1dc0370[1] = y * 16 + 29184;
            g_1dc0370[2] = -22477;
            g_1dc0370[3] = 0;
            q = g_1dc0370; g_1dc0370 = q + 4; q[4] = w * 16;
            g_1dc0370[1] = v * 16;
            g_1dc0370[2] = 0;
            g_1dc0370[3] = 0;
            q = g_1dc0370; g_1dc0370 = q + 4; q[4] = 128;
            g_1dc0370[1] = 128;
            g_1dc0370[2] = 128;
            g_1dc0370[3] = 128;
            q = g_1dc0370; g_1dc0370 = q + 4; q[4] = x1 * 16 + 27648;
            g_1dc0370[1] = y2 * 16 + 29184;
            g_1dc0370[2] = -22477;
            g_1dc0370[3] = 0;
            *(__int128 *)0x70000190 = 0;
            *(__int128 *)0x700000c0 = 0;
            *(int *)0x70000190 = 0x70000000;
            *(int *)0x700000c0 = 0x1000000c;
            g_1dc0370 += 4;
            FUN_0010cee0(0);
            FUN_00102810(g_9be688, (void *)0x700000c0);
            while (g_1000a000 & 0x100) ;
        }
    }
}
