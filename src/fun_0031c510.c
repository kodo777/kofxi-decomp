#include "symbols.h"
#include "port.h"

#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()

typedef struct {
    int x, y;
    void *p;
    short w, h;
    int a10;
    short s14;
    int a18, a1c, a20;
    char copy[0x3c];
    int a60, a64;
    float fx, fy;
    unsigned char c70;
    char pad[0x110 - 0x71];
    unsigned key;
    void (*fn)(void);
} Ent31c;

typedef struct { char pad[0x36]; unsigned char flag; char pad2; float depth; } Src31c;

extern void FUN_00127120(void *d, void *s, int n);
extern void gfx_drawSpriteCallback(void);
extern void gfx_drawSpriteOverlayCallback(void);

/* gfx_queueSpriteWithOverlay 0x31C510, 880 bytes */
/* desc: Appends a sprite draw entry to the depth-keyed queue, plus a second overlay entry when the source requests it. */
/* port: a20 is stored as int; callers pass int */
void gfx_queueSpriteWithOverlay(float fx, float fy, float depth, int x, int y, void *p,
                  int w, int h, unsigned char c, int a10, int a1c, int a18,
                  Src31c *src, int a60, PORT_REGW(long long) a20, int s14, int a64)
{
    Ent31c *e;
    int t;
    if (g_1da29f0 == 0 && a10 != 0 && a1c != 0 && w != 0 && h != 0 && x < 641
        && (int)(0.0f + x + fx * (w << 3)) >= 0 && y < 641
        && (int)(0.0f + y + fy * (h << 3)) >= 0) {
        if (g_1da29e0 >= 399) {
            ((Unal *)0)->v = 1;
        }
        e = (Ent31c *)((char *)g_1da4df0 + (g_1da29e0++ * 7) * 0x28);
        e->key = (unsigned)(1000.0f * depth) + 0x80000000;
        e->x = x;
        e->y = y;
        e->p = p;
        e->fx = fx;
        e->fy = fy;
        e->w = w;
        e->h = h;
        e->a10 = a10;
        e->s14 = s14;
        e->a18 = a18;
        e->a1c = a1c;
        t = a20;
        e->a20 = t;
        e->a64 = a64;
        e->c70 = c;
        FUN_00127120(e->copy, src, 60);
        e->a60 = a60;
        e->fn = gfx_drawSpriteCallback;
        if (src->flag != 0) {
            e = (Ent31c *)((char *)g_1da4df0 + (g_1da29e0++ * 7) * 0x28);
            e->key = (unsigned)(1000.0f * src->depth) + 0x80000000;
            e->x = x;
            e->y = y;
            e->p = p;
            e->fx = fx;
            e->fy = fy;
            e->w = w;
            e->h = h;
            e->a10 = a10;
            e->s14 = s14;
            e->a18 = a18;
            e->a1c = a1c;
            e->a20 = t;
            e->a64 = a64;
            e->c70 = c;
            FUN_00127120(e->copy, src, 60);
            e->a60 = a60;
            e->fn = gfx_drawSpriteOverlayCallback;
        }
    }
}
