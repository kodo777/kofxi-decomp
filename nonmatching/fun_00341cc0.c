/* NON-MATCHING best attempt: best 99.9%: objdiff 100% but image differs: target 'slti at,a1,3' (early-return on g_1dde818<3), ours 'slti a1,a1,3'; tried if>=3 block, early return, (int) cast, volatile g_1dde818. Needs volatile g_1ddea94/aa8/aac/ddea78 (in symbols.h), local m=g_1ddea78 for first uses, g_3d3ef8 sym */
#include "symbols.h"
#include "divcheck.h"

typedef struct { char pad[16]; int *data; } Task;
extern Task *task_create(void (*fn)(void), char *name, int a, int b, int c);
extern void FUN_0014e3f0(int, int);
extern void FUN_00342680(void);
extern void FUN_0033ea40(void);
extern void FUN_00331180(void);
extern char s_404f08[];
extern unsigned g_3d3ee8[];
extern unsigned g_3d3ef8[];
extern int g_1ddea70;

/* FUN_00341cc0 0x341CC0, 2048 bytes */
void FUN_00341cc0(void)
{
    int pad = (short)(*(short *)&g_9bea20 | *(short *)&g_9bea2c);
    int pad2 = (short)(*(short *)&g_9bea22 | *(short *)&g_9bea2e);
    short s2;
    int s3, s1;

    if (pad & 0x80) {
        g_1ddea98 += 2.0f;
        if (pad & 0x800) g_1ddea98 += 4.0f;
    }
    if (pad & 0x20) {
        g_1ddea98 -= 2.0f;
        if (pad & 0x800) g_1ddea98 -= 4.0f;
    }
    if (pad & 0x40) {
        g_1ddea9c -= 2.0f;
        if (pad & 0x800) g_1ddea9c -= 4.0f;
    }
    if (pad & 0x10) {
        g_1ddea9c += 2.0f;
        if (pad & 0x800) g_1ddea9c += 4.0f;
    }
    if (pad & 0x8000) {
        g_1ddea94 -= 0.05f;
        if (g_1ddea94 < 0.25f) g_1ddea94 = 0.25f;
    }
    if ((int)g_1dde818 < 3) return;
    {
        if (pad & 0x1000) {
            g_1ddea94 += 0.05f;
            if (!(g_1ddea94 <= 2.0f)) g_1ddea94 = 2.0f;
        }
        {
            float v = 320.0f + (float)g_1ddeaa8 / 2.0f * g_1ddea94;
            if (!(g_1ddea98 < v)) g_1ddea98 = v;
        }
        {
            float v = -(320.0f + (float)g_1ddeaa8 / 2.0f * g_1ddea94);
            if (g_1ddea98 < v) g_1ddea98 = v;
        }
        {
            float v = -(224.0f + (float)g_1ddeaac / 2.0f * g_1ddea94);
            if (g_1ddea9c < v) g_1ddea9c = v;
        }
        {
            float v = 224.0f + (float)g_1ddeaac / 2.0f * g_1ddea94;
            if (!(g_1ddea9c <= v)) g_1ddea9c = v;
        }
        s2 = pad2;
        if (s2 & 0x2000) {
            FUN_0014e3f0(0x126, 0);
            FUN_003410b0();
        }
        if (s2 & 0x4000) {
            FUN_0014e3f0(0x13e, 0);
            g_1ddea70 = 3;
            g_9bea22 = 0;
            g_9bea2e = 0;
            if (g_1ddea78 == 2) {
                FUN_00342680();
                return;
            }
            FUN_00156380((int)FUN_0033ea40);
            g_1dde818 = 0;
            g_1dde7e8 = 0xFF;
            g_1ddea60 = 1;
            g_1dde820 = g_1ddea78 + 15;
            {
                int *t = task_create(FUN_00331180, s_404f08, 0, 0x34, 0)->data;
                t[2] = g_1ddea78;
                t[4] = 0x5A;
                t[3] = 1;
                t[4] = 0;
                t[5] = 0;
            }
        } else if (s2 & 0x300) {
            int m = g_1ddea78;
            if (m == 2) {
                int s0 = g_1ddea68 + g_1ddea64 * g_3d3ee8[m];
                s3 = s0;
                if (s2 & 0x200) s1 = 1;
                else if (s2 & 0x100) s1 = -1;
                do {
                    s3 += s1;
                    if (s3 < 16) s3 = g_3d3ef8[g_1ddea78] - 1;
                    else if ((unsigned)s3 >= g_3d3ef8[g_1ddea78]) s3 = 16;
                } while (!FUN_003416c0(s3));
                if (s0 != s3) {
                    g_1ddea64 = (unsigned)s3 / g_3d3ee8[g_1ddea78];
                    g_1ddea68 = (unsigned)s3 % g_3d3ee8[g_1ddea78];
                    g_1dde818 = 0;
                }
            } else {
                int s0 = g_1ddea68 + g_1ddea64 * g_3d3ee8[m];
                s3 = s0;
                do {
                    if (s2 & 0x200) s3++;
                    else if (s2 & 0x100) s3--;
                    if (s3 < 0) s3 = g_3d3ef8[g_1ddea78] - 1;
                    else if ((unsigned)s3 >= g_3d3ef8[g_1ddea78]) s3 = 0;
                } while (!FUN_003416c0(s3));
                if (s0 != s3) {
                    g_1ddea64 = (unsigned)s3 / g_3d3ee8[g_1ddea78];
                    g_1ddea68 = (unsigned)s3 % g_3d3ee8[g_1ddea78];
                    g_1dde818 = 0;
                }
            }
        } else if (s2 & 8) {
            g_1ddea74 = !g_1ddea74;
        }
    }
}
