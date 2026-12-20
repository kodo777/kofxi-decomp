/* NON-MATCHING best attempt: best 89.3%: g_9bdae0|=2; g_gameMode=14; g_1ddfe40=0 order improved from 85.4% to 89.3% (lbu/sb and store schedule closer); remaining 8-code/1-nonreg-word diff in li a0,14/lui v1 scheduling and g_1ddfe40 address colouring. Prior best 85.4% details: file_invalidateLoadCache takes void; original order 9bdae0,1ddfe40,gameMode. Statement order 9bdae0,gameMode,1ddfe40 is best; other 5 permutations 62-70%. Next: local/temp around g_1ddfe40/g_gameMode or permuter. */
#include "symbols.h"

extern void net_startScreenExitFade(void (*)(void));
extern void file_invalidateLoadCache(void);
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
    g_1ddfe48 = 0;
    g_9e9478 = 0x10000;
    g_9bdae0 |= 2;
    g_gameMode = 14;
    g_1ddfe40 = 0;
    file_invalidateLoadCache();
    FUN_00301ae0(0, 9);
    gfx_initUiQuadBuffers();
    net_startMatchModeSetup(0);
}
