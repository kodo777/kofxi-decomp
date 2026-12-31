#include "symbols.h"
extern void gfx_drawFullScreenQuad(int);

/* gfx_drawBlackFade 0x17A400, 48 bytes */
/* desc: Draws the full-screen quad in black with the alpha clamped to 255. */
void gfx_drawBlackFade(int a)
{
    if (a > 255) {
        a = 255;
    }
    gfx_drawFullScreenQuad(a << 24);
}

int func_0017A420(int *unused, int *p)
{
    return p[3] = p[2];
}
