/* NON-MATCHING best attempt: best 71.7% (was 69.0%): assigning p3=base+base[3] BEFORE p2=base+base[2] fixes the prologue load order (lw 8 then 0xc) and p3=s0, 69->71.7%. optsweep pragma opt_common_subs off made it worse here (63.8%, frame 0x170 vs 0x1c0: target keeps the hoisted lui/g_1dc0370 spills, so no CSE-off). Moving h=e[48] after x: no gain. Declaring i/s0 before e: still 71.7%, just swaps which of e/p3 gets s0/s1. Left: e must be s1 and loop counter i must reuse p2's s2 (target: move s2,zero in beqz delay slot, then move s0,s1); ours allocates i to a fresh reg with an extra move before beqz; loop-head scheduling (target lhu idx/lwc1/lq gb/lw e+12 first) and 16 bytes short (1504 vs 1520) in the packet stores */
/* NON-MATCHING best attempt: best 64.7%: twin of 0x31c9d0 GS packet writer; frame 0x1a0 vs 0x1c0, s-reg allocation and per-store g_1dc0370 reload/hoist differ; 1 attempt, same levers as twin */
#include "symbols.h"

extern void FUN_001017f0();
extern void FUN_00101150();

typedef struct { long long v[12]; } PK;

/* FUN_0031cfa0 0x31CFA0, 1520 bytes */
void FUN_0031cfa0(int *a)
{
    unsigned int i;
    char *s0;
    char *gb = (char *)&g_9bd500;
    char *e =*(char **)(*(char **)(a + 2) + 16);
    char *base = *(char **)a;
    char *p3 = base + *(int *)(base + 12);
    char *p2 = base + *(int *)(base + 8);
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
    for (i = 0, s0 = e; i < (unsigned int)a[1]; i++, s0 += 12) {
        short *r = (short *)(*(char **)(gb + 12) + *(unsigned short *)(s0 + 60) * 6);
        int x = *(short *)(s0 + 62) + (short)(*(int *)(e + 12) >> 16);
        int h = *(short *)(e + 48);
        int y = *(short *)(s0 + 64) + (short)(*(int *)(e + 16) >> 16);
        int d = (int)(h * *(float *)(s0 + 68));
        int x1 = x + d;
        int y2, v, w, t1;
        if (g_9cb280)
            y = (y * 448) / 480;
        else
            y -= 16;
        y2 = y + d;
        v = r[1];
        t1 = v + (short)h;
        w = r[0] + (short)h;
        if (t1 > 512) {
            int *q;
            PK *pk;
            if (v < 512) {
                y += 512 - v;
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
            g_1dc0370[1] = (v - 512) * 16 + 8;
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
            g_1dc0370[1] = (t1 - 512) * 16;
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
