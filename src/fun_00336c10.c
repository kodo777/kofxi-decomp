#include "symbols.h"


/* gameOpts_reset 0x336C10, 144 bytes */
void gameOpts_reset(void)
{
    FUN_001272d8(&g_gameOpts.arcadeMode, 0, 11);
    g_gameOpts.arcadeMode = 1;
    g_gameOpts.o1 = 3;
    g_gameOpts.o2 = 2;
    g_gameOpts.o3 = 1;
    g_gameOpts.o5 = 3;
    g_gameOpts.o6 = 3;
    g_gameOpts.o7 = 0;
    g_gameOpts.o8 = 0;
    g_gameOpts.o9 = 0;
    g_gameOpts.oA = 0;
    g_gameOpts.o4 = 1;
}
