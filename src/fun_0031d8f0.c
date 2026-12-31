#define g_1dc0370 g_1dc0370_symbols_h
#include "symbols.h"
#include "ee_hw.h"
#undef g_1dc0370
extern int *g_1dc0370;   /* not volatile here, as in gfx_drawSpriteEntryPalettedCallback */

typedef struct {
    int p0, p4, p8;
    int col;
    int col2;
    int cx, cy;
    int x, y;
    unsigned int flags;
    int u, v;
    unsigned int w, h;
    float sx, sy;
} T31d8;

#define CEIL(d, e) { float t_ = (e); d = (int)t_; if ((float)d != t_) d++; }

/* gfx_drawScaledSpriteCallback 0x31D8F0, 1696 bytes */
/* desc: Draw-queue callback that draws a scaled, optionally flipped sprite from a texture already in video memory. */
void gfx_drawScaledSpriteCallback(void *arg)
{
    int x0, x1, y0, y1;
    int k;
    int a;
    unsigned int r, g, b;
    int u0, u1, v0, v1;
    T31d8 *o = (T31d8 *)arg;
    float cx = (float)o->cx;
    float cy = (float)o->cy;
    int ca;
    long *d;
    int *t;

    if (!(o->flags & 1)) {
        x0 = (int)(cx - (float)o->x * o->sx);
        CEIL(x1, cx + (float)(o->w - o->x) * o->sx);
    } else {
        x1 = (int)(cx - (float)(o->w - o->x) * o->sx);
        CEIL(x0, cx + (float)o->x * o->sx);
    }
    if (!(o->flags & 2)) {
        y0 = (int)(cy - (float)o->y * o->sy);
        CEIL(y1, cy + (float)(o->h - o->y) * o->sy);
    } else {
        y1 = (int)(cy - (float)(o->h - o->y) * o->sy);
        CEIL(y0, cy + (float)o->y * o->sy);
    }
    k = 0;
    u0 = o->u * 16 + 8;
    u1 = (o->u + o->w) * 16;
    v0 = o->v * 16 + 8;
    v1 = (o->v + o->h) * 16;
    a = (unsigned)(o->col & 0xff000000) >> 24;
    r = (o->col & 0xff0000) >> 16;
    g = (o->col & 0xff00) >> 8;
    b = o->col & 0xff;
    a = (a + 1) >> 1;
    r = (int)(r + 1) >> 1;
    g = (int)(g + 1) >> 1;
    b = (int)(b + 1) >> 1;
    if (o->col2 & 0xffffff) {
        k = 3;
        ca = (o->col2 & 0xff0000) >> 16;
        a += ca >> 1;
    }
    g_1dc0370 = (int *)g_700000d0;
    d = (long *)g_1dc0370;
    d[0] = 0x1000000000000004L;
    d[1] = 0xe;
    d[2] = 0;
    d[3] = 0x3f;
    d[4] = ((long)k << 35) | 0x2017e40621423ea0L;
    d[5] = 6;
    d[6] = 0;
    d[7] = 0x14;
    d[8] = 5;
    d[9] = 8;
    d[10] = 0x60ab400000008001L;
    d[11] = 0x513513;
    t = *(int *volatile *)&g_1dc0370;
    g_1dc0370 = t + 24;
    t[24] = u0;
    g_1dc0370[1] = v0;
    g_1dc0370[2] = 0;
    g_1dc0370[3] = 0;
    t = g_1dc0370;
    g_1dc0370 = t + 4;
    t[4] = r;
    g_1dc0370[1] = g;
    g_1dc0370[2] = b;
    g_1dc0370[3] = a;
    t = g_1dc0370;
    g_1dc0370 = t + 4;
    t[4] = x0 * 16 + 0x6c00;
    g_1dc0370[1] = g_9cb280 ? ((int)(y0 * 16 + 0x7100 - 0x8000u) * 448 / 480 + 0x8000) & ~15 : y0 * 16 + 0x7100;
    g_1dc0370[2] = -0x57cd;
    g_1dc0370[3] = 0;
    t = g_1dc0370;
    g_1dc0370 = t + 4;
    t[4] = u1;
    g_1dc0370[1] = v1;
    g_1dc0370[2] = 0;
    g_1dc0370[3] = 0;
    t = g_1dc0370;
    g_1dc0370 = t + 4;
    t[4] = r;
    g_1dc0370[1] = g;
    g_1dc0370[2] = b;
    g_1dc0370[3] = a;
    t = g_1dc0370;
    g_1dc0370 = t + 4;
    t[4] = x1 * 16 + 0x6c00;
    g_1dc0370[1] = g_9cb280 ? ((int)(y1 * 16 + 0x7100 - 0x8000u) * 448 / 480 + 0x8000) & ~15 : y1 * 16 + 0x7100;
    g_1dc0370[2] = -0x57cd;
    g_1dc0370[3] = 0;
    g_1dc0370 += 4;
    g_700000c0 = 0;
    *(int *)&g_700000c0 = 0x1000000c;
    g_70000190 = 0;
    *(int *)&g_70000190 = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_700000c0);
    while (EE_HW_R32(D2_CHCR) & 0x100)
        ;
}
