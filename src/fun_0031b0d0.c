#include "symbols.h"

#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()

typedef struct {
    int a0;
    int a4;
    int a8;
    int ac;
    int x;
    int y;
    int hw;
    int hh;
    int a20;
    int a24;
    int a28;
    unsigned int w;
    unsigned int h;
    float fx;
    float fy;
    char pad3c[0x110 - 0x3c];
    unsigned int key;
    void (*fn)(void *);
} Ent31b;

extern void gfx_drawSpriteTilesCallback(void *);

/* FUN_0031b0d0 0x31B0D0, 576 bytes */
void FUN_0031b0d0(int a0, float depth, float fx, float fy, int a1, int a2, int a3,
                  int cx, int cy, int c, int d, int e28, int w, int h)
{
    Ent31b *e;
    int x, y;
    int hw = *(volatile unsigned int *)&w * fx / 2.0f;
    int hh = *(volatile unsigned int *)&h * fy / 2.0f;
    int x0, x1, y0, y1;

    x = (float)cx + hw;
    y = (float)cy + hh;
    x0 = x - hw;
    x1 = x + hw;
    y0 = y - hh;
    y1 = y + hh;
    if (x0 > 640 || x1 < 0) return;
    if (y0 > 480 || y1 < 0) return;
    if (g_1da29e0 >= 400) {
        ((Unal *)0)->v = 1;
    }
    e = (Ent31b *)((char *)g_1da4df0 + (g_1da29e0++ * 7) * 0x28);
    e->key = (unsigned int)(1000.0f * depth) + 0x80000000;
    e->a0 = a0;
    e->a4 = 0;
    e->x = x0;
    e->y = y0;
    e->hw = (unsigned int)w >> 1;
    e->hh = (unsigned int)h >> 1;
    e->a20 = c;
    e->a24 = d;
    e->a28 = e28;
    e->w = w;
    e->h = h;
    e->a8 = a2;
    e->ac = a3;
    e->fx = fx;
    e->fy = fy;
    e->fn = gfx_drawSpriteTilesCallback;
}
