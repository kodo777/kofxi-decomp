#include "symbols.h"
#include "menuctx.h"

#define B(o) (*((unsigned char *)g_menuCtx + (o)))

extern char g_9bea26[];
extern unsigned char D_3998A0[];
extern int FUN_00342b80(int a, int b, int c);
extern int FUN_00342af0(int a, int b, int c);
extern void FUN_0014e3f0(int a, int b);
extern void FUN_002041a0(void);
extern void FUN_002041d0(int a);
extern void FUN_00203ea0(int a);
extern void FUN_00205210(void);
extern int FUN_00205860(int a, int b);
extern void FUN_002057c0(void);
extern void FUN_002062f0(int a);
extern void FUN_00208290(void);
extern void FUN_00208cf0(void);
extern void FUN_002097a0(void);

/* FUN_00208770 0x208770, 1120 bytes */
void FUN_00208770(void)
{
    int s0;
    int old;

    if (*(unsigned short *)((char *)&g_9bea22 + g_9e9480 * 12) & 0x4000) {
        if (B(0x61) != 0) {
            FUN_0014e3f0(0x13E, 0);
            B(0x61) = 0;
        } else {
            B(0x61) = 1;
            B(0x62) = 4;
            FUN_0014e3f0(0x13E, 0);
        }
    }
    if (B(0x61) == 0) {
        B(0x62) = FUN_00342af0(5, B(0x62), *(unsigned short *)((char *)&g_9bea22 + g_9e9480 * 12));
    }
    switch (B(0x62)) {
    case 0:
        s0 = g_menuCtx->f0;
        g_menuCtx->f0 = FUN_00342b80(0x30, s0, *(unsigned short *)(g_9bea26 + g_9e9480 * 12));
        g_menuCtx->f0 = FUN_00205860(s0, g_menuCtx->f0);
        B(0x4F1) = 0;
        B(0x4F8) = 0;
        if (s0 != g_menuCtx->f0) {
            B(0x64) = 0;
            FUN_002041a0();
            FUN_002062f0(g_menuCtx->f5C);
            FUN_00203ea0(D_3998A0[g_menuCtx->f0]);
        }
        break;
    case 2:
    case 1:
        B(0x4F1) = 1;
        B(0x4F8) = 10;
        old = g_menuCtx->f20;
        g_menuCtx->f20 = B(0x62) == 2;
        if (old != g_menuCtx->f20) {
            FUN_00205210();
        }
        {
            unsigned short t = *(unsigned short *)((char *)&g_9bea22 + g_9e9480 * 12);
            if (t & 0x2000) {
                B(0x4F0) = 1;
                g_1dde808 = 0;
                FUN_0014e3f0(0x126, 0);
                FUN_00156380((int)FUN_00208cf0);
                FUN_002041d0(1);
            } else if (t & 1) {
                FUN_0014e3f0(0x126, 0);
                FUN_002057c0();
                FUN_00205210();
            }
        }
        break;
    case 3:
        B(0x4F8) = 0;
        if (*(unsigned short *)((char *)&g_9bea22 + g_9e9480 * 12) & 0x2000) {
            FUN_0014e3f0(0x126, 0);
            *(int *)((char *)g_menuCtx + 0x40) = 0;
            FUN_002062f0(g_menuCtx->f5C);
            FUN_00156380((int)FUN_00208290);
        }
        break;
    case 4:
        B(0x4F8) = 0;
        if (B(0x61) != 0) {
            B(0x63) = FUN_00342b80(2, B(0x63), *(unsigned short *)(g_9bea26 + g_9e9480 * 12));
        }
        if (*(unsigned short *)((char *)&g_9bea22 + g_9e9480 * 12) & 0x2000) {
            if (B(0x61) != 0) {
                if (B(0x63) != 0) {
                    FUN_0014e3f0(0x126, 0);
                    FUN_002062f0(g_menuCtx->f5C);
                    FUN_00156380((int)FUN_002097a0);
                } else {
                    FUN_0014e3f0(0x13E, 0);
                    B(0x61) = 0;
                }
            } else {
                FUN_0014e3f0(0x126, 0);
                B(0x61) = 1;
            }
        }
        break;
    }
}
