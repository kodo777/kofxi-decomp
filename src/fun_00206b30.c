#include "symbols.h"

extern void gfx_drawSpriteQuadLinear(int, int, int, int, int, int, int, int, int, int, int, int);
extern void gfx_drawSpriteQuadLinearBright(int, int, int, int, int, int, int, int, int, int, int, int);
extern void gfx_drawSpriteQuadBlend75(int, int, int, int, int, int, int, int, int, int, int, int);
extern void gfx_drawSpriteQuadBlend50(int, int, int, int, int, int, int, int, int, int, int, int);
extern void gfx_drawSpriteQuadBlend25(int, int, int, int, int, int, int, int, int, int, int, int);
extern void gfx_drawSpriteQuadNearest(int, int, int, int, int, int, int, int, int, int, int, int);

/* FUN_00206b30 0x206B30, 704 bytes */
void FUN_00206b30(int x, int y, int u, int v, int s, unsigned char fl)
{
    int r = x + u * 16;
    int b = y + v * 16;
    int c2, c4, c3, c1, k;

    if (fl & 2) {
        k = u * 8;
        c2 = 0;
        if (r < 64) return;
        if (r > 304) {
            c2 = (r - 304) / 2;
            r = 304;
        }
        if (x < 64) {
            k -= (64 - x) / 2;
            x = 64;
        }
        c2 <<= 4;
        c4 = k * 16 - 8;
    } else {
        c4 = 0;
        c2 = u * 128 + 8;
        c4 <<= 4;
    }
    if (fl & 1) {
        c3 = 0;
        k = v * 8 - 8;
        if (y < 80) {
            k -= (80 - y) / 2;
            y = 80;
        }
        if (b > 400) {
            c3 = (b - 400) / 2;
            b = 400;
        }
        c3 <<= 4;
        c1 = k * 16 - 8;
    } else {
        c3 = v * 8;
        k = 0;
        if (y < 80) {
            k = (80 - y) / 2;
            y = 80;
        }
        if (b > 416) {
            c3 = c3 - (b - 416) / 2;
            b = 416;
        }
        c3 <<= 4;
        c1 = k * 16 + 8;
    }
    s = (s + 1) >> 1;
    switch (g_9cb281) {
    case 0: gfx_drawSpriteQuadLinear(x, y, r, b, c4, c1, c2, c3, 128, 128, 128, s); break;
    case 1: gfx_drawSpriteQuadLinearBright(x, y, r, b, c4, c1, c2, c3, 128, 128, 128, s); break;
    case 2: gfx_drawSpriteQuadBlend75(x, y, r, b, c4, c1, c2, c3, 128, 128, 128, s); break;
    case 3: gfx_drawSpriteQuadBlend50(x, y, r, b, c4, c1, c2, c3, 128, 128, 128, s); break;
    case 4: gfx_drawSpriteQuadBlend25(x, y, r, b, c4, c1, c2, c3, 128, 128, 128, s); break;
    case 5: gfx_drawSpriteQuadNearest(x, y, r, b, c4, c1, c2, c3, 128, 128, 128, s); break;
    }
}
