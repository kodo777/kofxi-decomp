#include "symbols.h"

/* gfx_resetPrintPacket 0x31EA70, 32 bytes */
/* desc: Rewinds the print-text packet pointer and its glyph count. */
void gfx_resetPrintPacket(void)
{
    g_1da2a98 = g_1da2ab0;
    g_1da2a90 = 0;
}
