/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_1da4df0 g_1da4df0_shared_h
#include "symbols.h"
#undef g_1da4df0

typedef struct {
    signed char q[0x18];
    unsigned char b12;
    signed char q1[3];
    unsigned short w;
    unsigned short h;
} T31a9d0;
typedef struct {
    T31a9d0 *t;
    int k4;
    int k8;
    int kC;
    int x;
    int y;
    int k18;
    int k1C;
    int k20;
    int k24;
    int k28;
    int w;
    int h;
    float sx;
    float sy;
    int ang;
    int k40;
    signed char q[0xCC];
    unsigned int z;
    void (*fn)(void);
} S31a9d0;
void gfx_drawSpriteEntryCallback(void);
void gfx_drawSpriteEntryRotatedCallback(void);
void gfx_drawSpriteEntryPalettedCallback(void);
void gfx_drawSpriteEntryPagedCallback(void);
void gfx_drawSpriteEntryWideCallback(void);
void gfx_drawSpriteEntryWideCachedCallback(void);
void gfx_drawSpriteEntryRotatedPagedCallback(void);
void gfx_queueTexturedSprite(T31a9d0 *, int, int, int, float, float, float, int, int, int, int, int, unsigned int, unsigned int, unsigned short);

extern S31a9d0 g_1da4df0[400];
/* gfx_queueTexturedSprite 0x31A9D0, 896 bytes */
/* desc: Culls a scaled sprite against the screen and adds it to the draw queue with the callback for its texture size, format and
 * angle. */
void gfx_queueTexturedSprite(T31a9d0 *t, int i, int a, int b, float z, float sx, float sy, int x, int y, int c, int u, int v, unsigned int w,
                   unsigned int h, unsigned short ang)
{
    int ww;
    unsigned char k8;
    int x2;
    int y2;
    int hh;
    int n;
    int r0;
    int b0;
    S31a9d0 *e;
    n = (w * sx) / 2;
    hh = (h * sy) / 2;
    x2 = x + ((float)n);
    y2 = y + ((float)hh);
    r0 = x2 + n;
    ww = y2 - hh;
    b0 = y2 + hh;
    if (((x2 - n) > 0x280) || (r0 < 0)) {
        return;
    }
    if ((ww > 0x1E0) || (b0 < 0)) {
        return;
    }
    if (g_1da29e0 >= 400) {
        *((int *)1) = 1;
    }
    e = &g_1da4df0[g_1da29e0++];
    e->z = ((unsigned int)(1000.0f * z)) + 0x80000000;
    e->t = t;
    t = e->t;
    e->k4 = 0;
    e->x = x2;
    e->y = y2;
    e->k18 = w / 2;
    e->k1C = h / 2;
    e->k20 = c;
    e->k24 = u;
    e->k28 = v;
    e->w = w;
    e->h = h;
    e->k8 = a;
    e->kC = b;
    e->sx = sx;
    e->sy = sy;
    e->ang = (ang * 360) / 36000u;
    e->fn = gfx_drawSpriteEntryCallback;
    if (ang) {
        e->fn = gfx_drawSpriteEntryRotatedCallback;
    }
    if ((t->w > 0x100) || (t->h > 0x100)) {
        e->fn = gfx_drawSpriteEntryPagedCallback;
        n = t->b12;
        if ((t->w == 0x400) && (n != 2)) {
            e->fn = gfx_drawSpriteEntryWideCallback;
            if ((g_sceneId == 0x303) || (g_sceneId == 0x102)) {
                e->fn = gfx_drawSpriteEntryWideCachedCallback;
            }
        }
        if (ang) {
            e->fn = gfx_drawSpriteEntryRotatedPagedCallback;
        }
    }
    if (((*((int *)(&t->b12))) & 0xFF00) == 0x700) {
        if ((t->w > 0x100) || (t->h > 0x100)) {
            *((int *)1) = 1;
        }
        e->k4 = g_1da4380[i];
        e->fn = gfx_drawSpriteEntryPalettedCallback;
    }
}
