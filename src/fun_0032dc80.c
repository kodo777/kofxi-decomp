#include "symbols.h"

extern void FUN_001017f0(void *, void *);
extern void FUN_00101150(int, int);

/* gfx_uploadSpritePalette 0x32DC80, 608 bytes */
/* desc: Converts a sprite's 16-colour 15-bit palette to 32-bit with an additive tint and uploads it, unless the same palette and
 * tint are already loaded. */
void gfx_uploadSpritePalette(unsigned short *pal, unsigned int tint)
{
    int sr, sg, sb;
    int i;
    int tg, tr, tb;
    int r, g, b;
    unsigned int c;

    if (g_1da4780 != (int)pal || tint != g_1dcf398) {
        tr = (tint & 0xff0000) >> 16;
        tg = (tint & 0xff00) >> 8;
        tb = tint & 0xff;
        g_1dde4c0[0] = 0;
        sb = 0;
        sg = 0;
        sr = 0;
        for (i = 1; i < 16; i++) {
            c = pal[i];
            r = ((c >> 10 & 0x1f) * 255) / 31;
            r += tr;
            g = ((c >> 5 & 0x1f) * 255) / 31;
            b = ((c & 0x1f) * 255) / 31;
            r = (r > 255) ? 255 : r;
            g = (g + tg > 255) ? 255 : g + tg;
            b = (b + tb > 255) ? 255 : b + tb;
            g_1dde4c0[i] = r | ((b << 16) | 0x80000000 | (g << 8));
            sr += r;
            sb += b;
            sg += g;
        }
        g_1dde4c0[0] = (sr / 15) | (((sb / 15) << 16) | ((sg / 15) << 8));
        FUN_001014c8(g_1dde700, 16000, 1, 0, 0, 0, 8, 2);
        FUN_0010cee0(0);
        FUN_001017f0(g_1dde700, g_1dde4c0);
        FUN_00101150(0, 0);
        g_1da4780 = (int)pal;
        g_1dcf398 = tint;
    }
}
