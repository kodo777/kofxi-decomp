#include "symbols.h"

/* gfx_setFadeColors: corner colours 0xAARRGGBB of the full-screen fade/transition quad (topLeft, topRight, bottom for both bottom corners); converted for the GS when drawn. PCSX2-confirmed.
 * gfx_setFadeColors 0x31E7F0, 48 bytes */
void gfx_setFadeColors(int topLeft, int topRight, int bottom)
{
    g_1da2a00 = topLeft;
    g_1da2a04 = topRight;
    g_1da2a08 = bottom;
    g_1da2a0c = bottom;
}
