#include "symbols.h"

typedef struct {
    int a;            /* 0 */
    int b;            /* 4 */
    int pad8;
    unsigned short w; /* 12 */
    unsigned short h; /* 14 */
    char pad10[4];
    short n;          /* 20 */
    char pad16[0x4a];
    int mode;         /* 96 */
    char pad64[4];
    float fx;         /* 104 */
    float fy;         /* 108 */
    unsigned char flags; /* 112 */
} Cell;

extern void gfx_drawSpriteQuadLinear();
extern void gfx_drawSpriteQuadLinearBright();
extern void gfx_drawSpriteQuadBlend75();
extern void gfx_drawSpriteQuadBlend50();
extern void gfx_drawSpriteQuadBlend25();
extern void gfx_drawSpriteQuadNearest();

/* gfx_drawSpriteCell 0x32F4B0, 560 bytes */
/* desc: Computes a scaled, optionally flipped sprite rectangle and draws it with the routine for the current blend mode. */
void gfx_drawSpriteCell(Cell *p)
{
    int a = p->a;
    int b = p->b;
    int w = p->w * 8;
    int h = p->h * 8;
    int x = 0.0f + a + p->fx * w;
    int y = 0.0f + b + p->fy * h;
    int t0, t1, t2, t3, n;

    if (p->flags & 2) {
        t2 = 0;
        t0 = (w << 4) - 8;
    } else {
        t2 = w << 4;
        t0 = 8;
    }
    if (p->flags & 1) {
        t3 = 0;
        t1 = (h << 4) - 8;
    } else {
        t3 = h << 4;
        t1 = 8;
    }
    n = (p->n + 1) >> 1;
    if (p->mode == 8192) {
        if (n >= 128) {
            switch (g_9cb281) {
            case 0: gfx_drawSpriteQuadLinear(a, b, x, y, t0, t1, t2, t3, 128, 128, 128, n); break;
            case 1: gfx_drawSpriteQuadLinearBright(a, b, x, y, t0, t1, t2, t3, 128, 128, 128, n); break;
            case 2: gfx_drawSpriteQuadBlend75(a, b, x, y, t0, t1, t2, t3, 128, 128, 128, n); break;
            case 3: gfx_drawSpriteQuadBlend50(a, b, x, y, t0, t1, t2, t3, 128, 128, 128, n); break;
            case 4: gfx_drawSpriteQuadBlend25(a, b, x, y, t0, t1, t2, t3, 128, 128, 128, n); break;
            case 5: gfx_drawSpriteQuadNearest(a, b, x, y, t0, t1, t2, t3, 128, 128, 128, n); break;
            }
        } else {
            gfx_drawSpriteQuadLinear(a, b, x, y, t0, t1, t2, t3, 128, 128, 128, n);
        }
    } else {
        gfx_drawSpriteQuadNearest(a, b, x, y, t0, t1, t2, t3, 128, 128, 128, n);
    }
}
