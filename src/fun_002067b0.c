#pragma divbyzerocheck on
#include "symbols.h"
#include "menuctx.h"
#include "divcheck.h"

extern void gfx_drawSpriteQuadLinear(int, int, int, int, int, int, int, int, int, int, int, int);
extern void gfx_drawSpriteQuadLinearBright(int, int, int, int, int, int, int, int, int, int, int, int);
extern void gfx_drawSpriteQuadBlend75(int, int, int, int, int, int, int, int, int, int, int, int);
extern void gfx_drawSpriteQuadBlend50(int, int, int, int, int, int, int, int, int, int, int, int);
extern void gfx_drawSpriteQuadBlend25(int, int, int, int, int, int, int, int, int, int, int, int);
extern void gfx_drawSpriteQuadNearest(int, int, int, int, int, int, int, int, int, int, int, int);

/* FUN_002067b0 0x2067B0, 896 bytes */
void FUN_002067b0(int x, int y, int w, int h, int a, unsigned char flags)
{
    int ex, ey, d;
    int t, s;
    int u0, u1, v0, v1;

    if (g_menuCtx->f18) {
        ex = x + w * 8;
        ey = y + h * 8;
        d = 1;
    } else {
        ex = x + w * 16;
        ey = y + h * 16;
        d = 2;
    }

    if (flags & 2) {
        t = w * 8;
        u1 = 0;
        if (ex <= 64) return;
        if (x >= 304) return;
        if (ex >= 304) {
            u1 = (ex - 304) / d;
            ex = 304;
        }
        if (x < 64) {
            t -= (64 - x) / d;
            x = 64;
        }
        s = t * 16;
        u1 = u1 + 1;
        u0 = s - 8;
        u1 = u1 * 16;
    } else {
        u0 = 0;
        u1 = w * 8;
        if (x >= 304) return;
        if (ex < 64) return;
        if (x < 64) {
            u0 = (64 - x) / d;
            x = 64;
        }
        if (ex > 304) {
            u1 -= (ex - 304) / d;
            ex = 304;
        }
        u0 = u0 * 16;
        u1 = u1 * 16;
    }

    if (flags & 1) {
        t = h * 8 - 8;
        v1 = 0;
        if (ey >= 417) return;
        if (y < 130) {
            t -= (130 - y) / d;
            y = 130;
        }
        if (ey > 400) {
            v1 = (ey - 400) / d;
            ey = 400;
        }
        v0 = t * 16 - 8;
        v1 = v1 * 16;
    } else {
        v1 = h * 8;
        t = 0;
        if (y >= 417) return;
        if (ey < 130) return;
        if (y < 130) {
            t = (130 - y) / d;
            y = 130;
        }
        if (ey > 416) {
            v1 -= (ey - 416) / d;
            ey = 416;
        }
        v1 = v1 * 16;
        v0 = t * 16 + 8;
    }

    t = (a + 1) >> 1;
    switch (g_9cb281) {
    case 0: gfx_drawSpriteQuadLinear(x, y, ex, ey, u0, v0, u1, v1, 128, 128, 128, t); break;
    case 1: gfx_drawSpriteQuadLinearBright(x, y, ex, ey, u0, v0, u1, v1, 128, 128, 128, t); break;
    case 2: gfx_drawSpriteQuadBlend75(x, y, ex, ey, u0, v0, u1, v1, 128, 128, 128, t); break;
    case 3: gfx_drawSpriteQuadBlend50(x, y, ex, ey, u0, v0, u1, v1, 128, 128, 128, t); break;
    case 4: gfx_drawSpriteQuadBlend25(x, y, ex, ey, u0, v0, u1, v1, 128, 128, 128, t); break;
    case 5: gfx_drawSpriteQuadNearest(x, y, ex, ey, u0, v0, u1, v1, 128, 128, 128, t); break;
    }
}
