/* NON-MATCHING best attempt: best 69.0% (was 64.7%): applied twin 0x31c9d0 fixes: PK struct view (typedef struct{long long v[12];}PK; pk=(PK*)g_700000d0) for the header, DMA end tag *(int*)0x70000190=0x70000000 (not 0x70000370), (short) casts on (e+12)>>16, (e+16)>>16 and h; ours 1504 vs 1520 bytes. Left: s1/s2 swapped for e vs p2 (target e=s1,p2=s2; ours e=s2,p2=s1; base-first decl 67.9%, declaring p2/p3 before e with the same assignment order: no change), loop init (target i=0 in beqz delay slot then move s0,s1; ours an extra move s1,zero before it), loop-head load order (target lhu idx/lwc1 first, ours lh h first), 128 not hoisted into s6, g_1dc0370 lui hoisting/spills */
/* NON-MATCHING best attempt: best 64.7%: twin of 0x31c9d0 GS packet writer; frame 0x1a0 vs 0x1c0, s-reg allocation and per-store g_1dc0370 reload/hoist differ; 1 attempt, same levers as twin */
#include "symbols.h"

extern void FUN_001017f0();
extern void FUN_00101150();

typedef struct { long long v[12]; } PK;

/* FUN_0031cfa0 0x31CFA0, 1520 bytes */
void FUN_0031cfa0(int *a)
{
    char *gb = (char *)&g_9bd500;
    char *e = *(char **)(*(char **)(a + 2) + 16);
    char *base = *(char **)a;
    char *p2 = base + *(int *)(base + 8);
    char *p3 = base + *(int *)(base + 12);
    unsigned int i;
    char *s0;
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
        int h = *(short *)(e + 48);
        int x = *(short *)(s0 + 62) + (short)(*(int *)(e + 12) >> 16);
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
