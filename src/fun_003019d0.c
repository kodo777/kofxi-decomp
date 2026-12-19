#include "symbols.h"

/* gfx_loadTextureSlot 0x3019D0, 240 bytes */
void gfx_loadTextureSlot(int arg0, int arg1)
{
    int slot = arg0 & 0xff;

    FUN_001014c8(g_1cc2180 + slot * 0x60, (short)((slot << 9) + 0x3480), 4, 0x13, 0, 0, 0x100, 0x200);
    FUN_001014c8(g_1cc1e80 + slot * 0x60, (short)(slot * 4 + 0x3e80), 1, 0, 0, 0, 0x10, 0x10);
    {
        unsigned int s;
        s = slot;
        g_1cb0ce0[s] = arg1;
        g_1cb0cb0[s] = arg1 + 0x400;
    }
    gfx_resetUiPacketPtr();
    gfx_clearUiQuadQueue();
}
