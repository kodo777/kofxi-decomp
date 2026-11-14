#include "symbols.h"
#include "menuctx.h"

extern char g_9bea26[];
extern int FUN_00342b80(int a, int b, int c);
extern int FUN_00342af0(int a, int b, int c);
extern int FUN_00205960(int a, int b, int c);
extern void FUN_0014e3f0(int a, int b);
extern void FUN_00208660(void);
extern void FUN_002097a0(void);

/* FUN_002083a0 0x2083A0, 704 bytes */
void FUN_002083a0(int unused)
{
    int a2;
    int s0;
    int s1;
    int v0;
    int a0;
    int a1;
    unsigned short t = *(unsigned short *)((char *)&g_9bea22 + g_9e9480 * 12);

    if (t & 0x2000) {
        if (g_menuCtx->f0 == 0xFF) {
            FUN_0014e3f0(0x126, 0);
            FUN_00156380((int)FUN_002097a0);
        } else {
            *(int *)((char *)g_menuCtx + 0x38) = 0;
            *(int *)((char *)g_menuCtx + 0x40) = 0;
            FUN_0014e3f0(0x126, 0);
            FUN_001272d8((char *)g_menuCtx + 0x14, 0, 0x14);
            FUN_00156380((int)FUN_00208660);
            return;
        }
    } else if (t & 0x4000) {
        if (g_menuCtx->f1C == 0) {
            FUN_0014e3f0(0x13E, 0);
            FUN_00156380((int)FUN_002097a0);
        }
    }
    s0 = g_menuCtx->f14;
    s1 = g_menuCtx->f18;
    if (g_menuCtx->f0 != 0xFF) {
        g_menuCtx->f14 = FUN_00342b80(8, s0, *(unsigned short *)(g_9bea26 + g_9e9480 * 12));
    }
    g_menuCtx->f18 = FUN_00342af0(7, g_menuCtx->f18, *(unsigned short *)(g_9bea26 + g_9e9480 * 12));
    a2 = FUN_00208220();
    if ((unsigned)(g_menuCtx->f18 - 4) < 2) {
        if (g_menuCtx->f0 == 0xFF) {
            g_menuCtx->f14 = 6;
            s1 = 5;
            g_menuCtx->f18 = s1;
        }
        v0 = FUN_00205960(s0 + s1 * 8, g_menuCtx->f14 + g_menuCtx->f18 * 8, a2);
        if (v0 == 0xFF) {
            g_menuCtx->f14 = 7;
            g_menuCtx->f18 = 6;
        } else {
            g_menuCtx->f14 = v0 % 8;
            g_menuCtx->f18 = v0 / 8;
        }
    }
    if (g_menuCtx->f18 == 6) {
        g_menuCtx->f0 = 0xFF;
        g_menuCtx->f14 = 7;
    } else {
        g_menuCtx->f0 = g_menuCtx->f14 + g_menuCtx->f18 * 8;
    }
}
