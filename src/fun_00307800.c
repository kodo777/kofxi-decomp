#include "symbols.h"

/* gfx_setStillFadeByFrame 0x307800, 112 bytes */
/* desc: Sets the still image brightness from the frame number, fading in and then out. */
void gfx_setStillFadeByFrame(int a)
{
    g_1d11d48 = 0x80;
    if (a < 0x20) {
        g_1d11d48 = (a & 0xFF) << 2;
    } else if (a >= 0xC0) {
        g_1d11d48 = 0;
    } else if (a >= 0xA0) {
        g_1d11d48 = ((0xC0 - a) & 0xFF) << 2;
    }
}
