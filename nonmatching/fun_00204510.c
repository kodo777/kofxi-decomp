/* NON-MATCHING best attempt: best 98.9%: with #pragma opt_dead_code off (push/pop), 'int k = (unsigned char)(f4F0==3 ? 53 : 54)' (one andi, k in v1, fixes the k*12 use) and 'n = f1C ? 12 : f502' ternary (b+delay layout) went 94.5 -> 98.9%. Left: register-only shift in the prologue/early returns, ours one reg lower (ctx a1 vs a0, mode a3 vs t0, 2nd ctx a2 vs a3), and loop header loads f4FE before f4FC (target f4FC into s4 first). Moving 'mode' decl first: no change. Next: register-only, try permuter or r-loop bound temp / pragma variants */
#include "symbols.h"
#include "menuctx.h"

extern void FUN_00204480(int a0, int a1, char *a2);
extern int g_399820[];
extern int g_399860[];
extern char s_399c80[];
extern char s_39a10c[], s_39a118[], s_39a124[], s_39a130[];

/* FUN_00204510 0x204510, 896 bytes */
#pragma push
#pragma opt_dead_code off
void FUN_00204510(void)
{
    unsigned char mode;
    int k;
    int n;
    int *tbl;
    int c, r;
    int x;
    int y;
    int t;

    k = (unsigned char)(g_menuCtx->f4F0 == 3 ? 53 : 54);
    n = g_menuCtx->f1C != 0 ? 12 : g_menuCtx->f502;
    mode = g_menuCtx->f4FF;
    if (mode != 0 && g_menuCtx->f18 == 0)
        return;
    if (g_menuCtx->f8 == 0)
        return;
    if (g_menuCtx->f4F9 != g_menuCtx->f5C)
        return;
    if (mode == 0) {
        x = 336;
        tbl = g_399820;
        if (g_menuCtx->f4FA != g_menuCtx->f20)
            return;
    } else {
        x = 62;
        tbl = g_399860;
        if (g_menuCtx->f4FA != g_menuCtx->f65)
            return;
    }
    for (r = g_menuCtx->f4FC; r < g_menuCtx->f4FE + 1; r++) {
        for (c = g_menuCtx->f4FB; c < g_menuCtx->f4FD + 1; c++) {
            FUN_00204480(x + c * 16, tbl[r], s_399c80 + k * 12);
        }
    }
    if (g_menuCtx->f4F0 == 3 && ((unsigned)g_9bda70 & 0x1F) < 16) {
        y = x + 16.0f * ((unsigned int)g_menuCtx->f4FB + (g_menuCtx->f4FD - g_menuCtx->f4FB) / 2.0f);
        t = tbl[g_menuCtx->f4FC] - 16;
        if (g_menuCtx->f4FC > 0)
            FUN_00204480(y, t, s_39a10c);
        t = tbl[g_menuCtx->f4FE] + 16;
        if (g_menuCtx->f4FE < n - 1)
            FUN_00204480(y, t, s_39a118);
        t = x + (g_menuCtx->f4FB * 16 - 16);
        y = tbl[g_menuCtx->f4FC] + (tbl[g_menuCtx->f4FE] - tbl[g_menuCtx->f4FC]) / 2.0f;
        if (g_menuCtx->f4FB > 0)
            FUN_00204480(t, y, s_39a124);
        t = x + g_menuCtx->f4FD * 16 + 16;
        if (g_menuCtx->f4FD < 14)
            FUN_00204480(t, y, s_39a130);
    }
}
#pragma pop
