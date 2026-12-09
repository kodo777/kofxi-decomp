#include "symbols.h"

/* gfx_loadFixFont 0x19B790, 112 bytes */
/* desc: Loads "fix.pvp", sets up its texture and palette, and resets the string color setting. */
int gfx_loadFixFont(void)
{
    int r = gfx_registerImageStub(s_3def10, s_3660a8);
    gfx_setPaletteFormatStub(g_3660ac);
    gfx_uploadPaletteStub(0, g_3660b2, g_9bd540);
    gfx_setStringColor(-1);
    return r;
}
