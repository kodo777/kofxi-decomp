/* NON-MATCHING best attempt: best 85.4%: size matches (1252); remaining diffs are register numbering (s2 vs s0) and store/load scheduling in the g_9b9e10/40 copy block (target uses s4/s5 temps, frame 0xc0 vs ours); copy loop needs do-while to avoid unrolling; tried struct-like b[48] buffer, volatile (no effect) */
#include "symbols.h"

extern unsigned char g_9bdad0;
extern unsigned char g_9bdac8;
extern unsigned char g_9b9e10, g_9b9e11, g_9b9e12, g_9b9e13, g_9b9e14, g_9b9e15, g_9b9e16, g_9b9e17, g_9b9e18;
extern unsigned short g_9b9e1a, g_9b9e1c;
extern unsigned char g_9b9e1e, g_9b9e1f;
extern short g_9b9e20[];
extern unsigned char g_9b9e40, g_9b9e41, g_9b9e42, g_9b9e43, g_9b9e44, g_9b9e45, g_9b9e46, g_9b9e47, g_9b9e48,
    g_9b9e49, g_9b9e4a, g_9b9e4b, g_9b9e4c, g_9b9e4d, g_9b9e4e, g_9b9e4f, g_9b9e50;
extern void FUN_0019f6f0(void *p);
extern void FUN_0019f700(void *p);
extern int FUN_0019f710(void);
extern int FUN_0019f6c0(void);
extern void FUN_0014e130(void);
extern void FUN_001502a0(int a);
extern void FUN_0017c2b0(void);
extern void FUN_00174c70(void *a, void *b);
extern void FUN_001755e0(void *a, void *b);
extern void FUN_00175e70(void);

/* FUN_00174750 0x174750, 1264 bytes */
void FUN_00174750(void)
{
    unsigned char c[32];
    unsigned char b[48];
    int s2 = 0;
    int s3;
    int i;
    unsigned char m = g_gameMode;

    if (m != 1 && m != 3 && m != 5 && m != 8 && m != 7 && m != 10 && g_9e9478 == 0) {
    if (m == 6)
        s2 = 1;
    if (s2 == 0) {
        FUN_0019f6f0(c);
        FUN_0019f700(b);
        g_9bdad0 = 0;
        g_9b9e58 = FUN_0019f710();
        if (g_9b9e58 == 1) {
            FUN_0014e130();
        } else if (g_9b9e58 == 2) {
            FUN_0014e130();
        }
        if ((unsigned)(g_9b9e58 - 1) < 2) {
            if (c[1] == 0) {
                g_9bdad0 |= 3;
            } else {
                unsigned char k;
                for (k = 0; k < g_9bdaa0; k++) {
                    if (*(unsigned short *)(b + 16 + k * 8 + 4) != *(unsigned short *)((char *)&g_9b9e10 + k * 8 + 0x14))
                        g_9bdad0 |= (1 << k);
                }
            }
        }
        if (g_9bdad8 & 3) {
            if (g_9bdad0 != 0) {
                if ((g_sceneId & 0xff00) != 0x300)
                    g_9bdac8 = g_9bdad0;
                else
                    g_9bdac8 = 0;
            }
        }
        g_9b9e40 = c[0];
        g_9b9e41 = c[1];
        g_9b9e43 = c[3];
        g_9b9e4c = c[12];
        g_9b9e42 = c[2];
        g_9b9e46 = c[6];
        g_9b9e47 = c[7];
        g_9b9e4f = c[15];
        g_9b9e48 = c[8];
        g_9b9e50 = c[16];
        g_9b9e10 = b[0];
        g_9b9e44 = c[4];
        g_9b9e45 = c[5];
        g_9b9e49 = c[9];
        g_9b9e4a = c[10];
        g_9b9e4b = c[11];
        g_9b9e11 = b[1];
        g_9b9e12 = b[2];
        g_9b9e13 = b[3];
        g_9b9e14 = b[4];
        g_9b9e15 = b[5];
        g_9b9e16 = b[6];
        g_9b9e17 = b[7];
        g_9b9e4d = c[13];
        g_9b9e4e = c[14];
        g_9b9e18 = b[8];
        g_9b9e1a = *(unsigned short *)&b[10];
        g_9b9e1c = *(unsigned short *)&b[12];
        g_9b9e1e = b[14];
        g_9b9e1f = b[15];
        {
            short *d = g_9b9e20;
            short *sp = (short *)(b + 16);
            i = 8;
            do {
                i--;
                d[0] = sp[0];
                d[1] = sp[1];
                sp += 2;
                d += 2;
            } while (i > 0);
        }
    }
    if (FUN_0019f6c0() == 0) {
        s3 = 0;
        if (g_9bdaa0 > 0) {
            unsigned char j;
            for (j = 0; j < g_9bdaa0; j++)
                if (g_9bda58[j] & 3)
                    s3 = (s3 + 1) & 0xff;
        }
        {
            unsigned char n;
            for (n = 0; n < g_9bdaa0; n++) {
                unsigned char *p = &g_9bda58[n];
                if (*p & 4) {
                    FUN_001502a0(3);
                    *p &= 0xfb;
                }
                if (*p & 8) {
                    FUN_001502a0(4);
                    *p &= 0xf7;
                }
            }
        }
        if (s3 != 0)
            FUN_0017c2b0();
        else if (s2 == 0)
            FUN_00174c70(c, b);
        FUN_001755e0(c, b);
    } else {
        FUN_00175e70();
    }
    }
}
