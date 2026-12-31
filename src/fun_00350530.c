#include "symbols.h"
extern void menu_loadGraphics(int, int);

extern void file_invalidateLoadCache(int, int);

/* net_rematchAfterBattle 0x350530, 144 bytes */
/* desc: Called after an online battle: releases slots, reloads for game mode 14 and re-enters mode setup. */
void net_rematchAfterBattle(void)
{
    unsigned char t;
    g_9e9738 = 0;
    task_initPool();
    g_1dfbeb0 = 0;
    g_1dfbeb4 = 0;
    g_1dfbeb8 = 0;
    slots_releaseAll();
    slots_resetGlobals();
    t = g_9bdae0;
    g_9bdae0 = t | 2;
    g_gameMode = 14;
    file_invalidateLoadCache(14, t);
    menu_loadGraphics(0, 9);
    gfx_initUiQuadBuffers();
    net_startMatchModeSetup(0);
}
