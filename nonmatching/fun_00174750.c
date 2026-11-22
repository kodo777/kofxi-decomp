/* NON-MATCHING best attempt: best 88.6%: size matches; dropping the if(g_9bdaa0>0) guard around the count loop fixed the second-loop test (85.4->87.2), assigning sp=b+16 before the store block got t8 early (->88.6); still flag var in s0 (target s2, n-loop s0) and lbu/sb scheduling in the g_9b9e10/40 copy block differs (target loads c[12] into s4 first); one struct for 0x9b9e10-0x9b9e50 dest = no change; next: hoist d=g_9b9e20 and i=8 too, try flag as unsigned char / declaration order */
#include "symbols.h"

extern unsigned char g_9bdad0;
extern unsigned char g_9bdac8;
typedef struct {
    unsigned char b[9];
    unsigned char pad;
    unsigned short h1a, h1c;
    unsigned char b1e, b1f;
    short t[16];
    unsigned char c[17];
} S9b9e10;
extern S9b9e10 g_9b9e10;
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
    short *d, *sp;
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
        sp = (short *)(b + 16);
        g_9b9e10.c[0] = c[0];
        g_9b9e10.c[1] = c[1];
        g_9b9e10.c[3] = c[3];
        g_9b9e10.c[12] = c[12];
        g_9b9e10.c[2] = c[2];
        g_9b9e10.c[6] = c[6];
        g_9b9e10.c[7] = c[7];
        g_9b9e10.c[15] = c[15];
        g_9b9e10.c[8] = c[8];
        g_9b9e10.c[16] = c[16];
        g_9b9e10.b[0] = b[0];
        g_9b9e10.c[4] = c[4];
        g_9b9e10.c[5] = c[5];
        g_9b9e10.c[9] = c[9];
        g_9b9e10.c[10] = c[10];
        g_9b9e10.c[11] = c[11];
        g_9b9e10.b[1] = b[1];
        g_9b9e10.b[2] = b[2];
        g_9b9e10.b[3] = b[3];
        g_9b9e10.b[4] = b[4];
        g_9b9e10.b[5] = b[5];
        g_9b9e10.b[6] = b[6];
        g_9b9e10.b[7] = b[7];
        g_9b9e10.c[13] = c[13];
        g_9b9e10.c[14] = c[14];
        g_9b9e10.b[8] = b[8];
        g_9b9e10.h1a = *(unsigned short *)&b[10];
        g_9b9e10.h1c = *(unsigned short *)&b[12];
        g_9b9e10.b1e = b[14];
        g_9b9e10.b1f = b[15];
        {
            d = g_9b9e10.t;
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
        {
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
