/* gfx_appendPrintGlyph 0x31EB30: matched 2026-12-11 by scripts/declsweep.py (parked attempt with `hi` declared after `lo4`). */
/* this attempt keeps its own declaration of gfx_appendPrintGlyph (it clashes with symbols.h): symbols.h's is renamed out of the way */
#define gfx_appendPrintGlyph FUN_0031eb30_symbols_h
#include "symbols.h"
#undef gfx_appendPrintGlyph

#define W(o) (*(int *)(g_1da2a98 + (o)))

/* gfx_appendPrintGlyph 0x31EB30, 896 bytes */
/* desc: Appends the GS packet of one queued print character, a 16x16 glyph picked from the font texture by its index, and counts
 * it. */
void gfx_appendPrintGlyph(unsigned short *arg0)
{
    int a = arg0[0];
    int b = arg0[1];
    int c = arg0[2];
    int lo = c & 0xF;
    int lo4 = lo << 4;
    int hi = c & 0xF0;
    int u0 = (lo << 8) + 8;
    long long *p = (long long *)g_1da2a98;
    int y;

    p[0] = 0x1000000000000004LL;
    p[1] = 14;
    p[2] = 0;
    p[3] = 0x3F;
    p[4] = 0x2017E40621423EA0LL;
    p[5] = 6;
    p[6] = 0;
    p[7] = 20;
    p[8] = 5;
    p[9] = 8;
    p[10] = 0x60AB400000008001LL;
    p[11] = 0x513513;
    g_1da2a98 += 0x60;
    W(0) = u0;
    W(4) = (hi << 4) + 8;
    W(8) = 0;
    W(12) = 0;
    g_1da2a98 += 0x10;
    W(0) = 128;
    W(4) = 128;
    W(8) = 128;
    W(12) = 128;
    g_1da2a98 += 0x10;
    W(0) = (a << 4) + 0x6C00;
    if (g_9cb280 != 0) {
        y = (b << 4) + 0x7000;
        y -= 0x8000;
        y = y * 448 / 480 + 0x8000 & ~0xF;
    } else {
        y = (b << 4) + 0x7000;
    }
    W(4) = y;
    W(8) = 0;
    W(12) = 0;
    g_1da2a98 += 0x10;
    W(0) = (lo4 + 0x10) << 4;
    W(4) = (hi + 0x10) << 4;
    W(8) = 0;
    W(12) = 0;
    g_1da2a98 += 0x10;
    W(0) = 128;
    W(4) = 128;
    W(8) = 128;
    W(12) = 128;
    g_1da2a98 += 0x10;
    W(0) = ((a + 0x10) << 4) + 0x6C00;
    if (g_9cb280 != 0) {
        y = ((b + 0x10) << 4) + 0x7000;
        y -= 0x8000;
        y = y * 448 / 480 + 0x8000 & ~0xF;
    } else {
        y = ((b + 0x10) << 4) + 0x7000;
    }
    W(4) = y;
    W(8) = 0;
    W(12) = 0;
    g_1da2a98 += 0x10;
    g_1da2a90++;
}
