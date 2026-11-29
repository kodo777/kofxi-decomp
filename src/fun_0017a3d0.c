#include "symbols.h"
extern void FUN_0017a360(int);

/* gfx_drawWhiteFade 0x17A3D0, 48 bytes */
/* desc: Draws the full-screen quad in white with the alpha clamped to 255. */
void gfx_drawWhiteFade(int a)
{
    if (a > 255) {
        a = 255;
    }
    FUN_0017a360((a << 24) | 0xFFFFFF);
}
