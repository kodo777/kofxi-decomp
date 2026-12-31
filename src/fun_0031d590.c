#include "symbols.h"
extern void gfx_drawScaledSpriteCallback(void *p);

#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()

typedef struct { int id; int a4; int a8; int c; int d; int p14; int p18; int p1c; int p20; int p24; int p28; int p2c; int p30; int p34; float f38; float f3c; char pad[0x110 - 0x40]; int a; void (*fn)(void *); } Ent31d;

/* gfx_queueScaledSprite 0x31D590, 864 bytes */
/* desc: Culls a scaled sprite against the screen and adds it to the depth-sorted draw queue. */
void gfx_queueScaledSprite(unsigned int a, unsigned int b, int c, int d, int e, int f, int g, int h, int i, unsigned int j, unsigned int k, float x, float y, float z)
{
    int sx = (int)((double)(float)e + 0.5 * (double)(float)j);
    int sy = (int)((double)(float)f + 0.5 * (double)(float)k);
    int w = (float)j * y / 2.0f;
    int hh = (float)k * z / 2.0f;
    int x0 = sx - w;
    int x1 = sx + w;
    int y0 = sy - hh;
    int y1 = sy + hh;
    Ent31d *t;
    if (x0 > 640 || x1 < 0) return;
    if (y0 > 480 || y1 < 0) return;
        if (g_1da29e0 >= 400) {
            ((Unal *)0)->v = 1;
        }
        t = (Ent31d *)&g_1da4df0[g_1da29e0++];
        t->a = (unsigned)(1000.0f * x) + 0x80000000;
        t->id = 0;
        t->a4 = a;
        t->a8 = b;
        t->p14 = sx;
        t->p18 = sy;
        t->p1c = j >> 1;
        t->p20 = k >> 1;
        t->p24 = g;
        t->p28 = h;
        t->p2c = i;
        t->p30 = j;
        t->p34 = k;
        t->c = c;
        t->d = d;
        t->f38 = y;
        t->f3c = z;
        t->fn = gfx_drawScaledSpriteCallback;
}
