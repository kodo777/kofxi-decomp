#include "symbols.h"
extern void gfx_drawFullScreenQuad(int);

/* gfx_drawWhiteFade 0x17A3D0, 48 bytes */
/* desc: Draws the full-screen quad in white with the alpha clamped to 255. */
void gfx_drawWhiteFade(int a)
{
    if (a > 255) {
        a = 255;
    }
    gfx_drawFullScreenQuad((a << 24) | 0xFFFFFF);
}
