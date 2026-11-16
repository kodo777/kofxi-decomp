/* NON-MATCHING best attempt: best 65.3%: group B GS packet writer; frame 0x1d0 vs 0x1c0, s/a reg allocation (s1/s2 swapped), per-store g_1dc0370 reload/hoist differs, sp spill of &g_9bd500 placed differently; tried gb char* base local */
#include "symbols.h"

extern void FUN_001017f0();
extern void FUN_00101150();

typedef struct { int pad[3]; short *tbl; } T9bd;
typedef struct { char *base; int count; struct { int pad[4]; char *ent; } *sub; } A31c;
typedef struct { int pad[3]; char *tbl; } Tbl;

/* FUN_0031c9d0 0x31C9D0, 1488 bytes */
void FUN_0031c9d0(int *a)
{
    char *gb = (char *)&g_9bd500;
    char *base = *(char **)a;
    char *e = *(char **)(*(char **)(a + 2) + 16);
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
    s0 = e;
    for (i = 0; i < (unsigned int)a[1]; i++, s0 += 12) {
        int h = *(short *)(e + 48);
        unsigned short idx = *(unsigned short *)(s0 + 60);
        short *r = (short *)(*(char **)(gb + 12) + idx * 6);
        int x = *(short *)(s0 + 62) + (*(int *)(e + 12) >> 16);
        int y = *(short *)(s0 + 64) + (*(int *)(e + 16) >> 16);
        int d = (int)(h * *(float *)(s0 + 68));
        int x1, y1, v, w, y2;
        if (g_9cb280)
            y = (y * 448) / 480;
        else
            y -= 16;
        y2 = y + d;
        x1 = x + d;
        v = r[1] + h;
        w = r[0] + h;
        if (r[1] < 512) {
            int *q;
            if (v > 512) {
                y2 -= v - 512;
                v = 512;
            }
            g_1dc0370 = (int *)(g_700000d0);
            *(long long *)g_700000d0 = 4LL | (0x10000000LL << 32);
            *(long long *)(g_700000d0 + 8) = 14;
            *(long long *)(g_700000d0 + 16) = 0;
            *(long long *)(g_700000d0 + 24) = 63;
            *(long long *)(g_700000d0 + 32) = 0x69443480LL | (0x2017d00eLL << 32);
            *(long long *)(g_700000d0 + 40) = 6;
            *(long long *)(g_700000d0 + 48) = 0;
            *(long long *)(g_700000d0 + 56) = 20;
            *(long long *)(g_700000d0 + 64) = 5;
            *(long long *)(g_700000d0 + 72) = 8;
            *(long long *)(g_700000d0 + 80) = 0x8001LL | (0x60ab4000LL << 32);
            *(long long *)(g_700000d0 + 88) = 0x513513LL;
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
            q = g_1dc0370; g_1dc0370 = q + 4; q[4] = w * 16 + 8;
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
            *(int *)0x70000190 = 0x70000370;
            *(int *)0x700000c0 = 0x1000000c;
            g_1dc0370 += 4;
            FUN_0010cee0(0);
            FUN_00102810(g_9be688, (void *)0x700000c0);
            while (g_1000a000 & 0x100) ;
        }
    }
}
