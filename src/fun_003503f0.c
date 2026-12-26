#include "symbols.h"

extern void net_startScreenExitFade(void (*)(void));
extern void file_invalidateLoadCache(void);
extern void FUN_00301ae0(int, int);
extern void gfx_initUiQuadBuffers(void);
extern void net_startMatchModeSetup(int);
void FUN_00350400(void);

/* FUN_003503f0 0x3503F0, 16 bytes */
/* desc: Starts the screen's exit fade with FUN_00350400 to run after it. */
void FUN_003503f0(void)
{
    net_startScreenExitFade(FUN_00350400);
}

/* FUN_00350400 0x350400, 112 bytes */
/* desc: After the exit fade: game mode 0xE, load cache invalidated, UI quad buffers and the match-mode setup restarted. */
void FUN_00350400(void)
{
    g_9e9478 = 0x10000;
    g_1ddfe48 = 0;
    g_1ddfe40 = 0;
    g_9bdae0 |= 2;
    g_gameMode = 14;
    file_invalidateLoadCache();
    FUN_00301ae0(0, 9);
    gfx_initUiQuadBuffers();
    net_startMatchModeSetup(0);
}
