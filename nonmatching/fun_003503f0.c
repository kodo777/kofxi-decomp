/* NON-MATCHING best attempt: best 83.8% (saved; this round 70.0/67.6/67.6): FUN_00350400 target order is sw 1ddfe48, sw 9e9478, lbu 9bdae0(a1), sw 1ddfe40, sb gameMode, ori, sb 9bdae0 in jal delay slot, with separate lui for the 9bdae0 load (v0) and store (v1). CW always hoists our lbu above sw 9e9478, and volatile casts on BOTH the g_9e9478 store and the g_9bdae0 load change nothing (67.6%). The sibling net_rematchAfterBattle order (t=load; g_9bdae0=t|2; g_gameMode=14) gives 70.0% here. Untried: pragma schedule off / opt_propagation off with the volatile-load order, g_9bdae0 |= 2 written directly with a separate arg read, volatile g_9e9478 in symbols.h (the local cast did nothing, so this is unlikely to help) */
#include "symbols.h"

extern void net_startScreenExitFade(void (*)(void));
extern void file_invalidateLoadCache(int, int);
extern void FUN_00301ae0(int, int);
extern void gfx_initUiQuadBuffers(void);
extern void net_startMatchModeSetup(int);
void FUN_00350400(void);

/* FUN_003503f0 0x3503F0, 128 bytes */
void FUN_003503f0(void)
{
    net_startScreenExitFade(FUN_00350400);
}

void FUN_00350400(void)
{
    unsigned char t;

    g_1ddfe48 = 0;
    *(volatile unsigned int *)&g_9e9478 = 0x10000;
    t = *(volatile unsigned char *)&g_9bdae0;
    g_1ddfe40 = 0;
    g_gameMode = 14;
    g_9bdae0 = t | 2;
    file_invalidateLoadCache(14, t);
    FUN_00301ae0(0, 9);
    gfx_initUiQuadBuffers();
    net_startMatchModeSetup(0);
}
