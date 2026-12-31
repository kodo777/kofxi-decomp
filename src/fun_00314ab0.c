/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_1da4df0 g_1da4df0_shared_h
#include "symbols.h"
#undef g_1da4df0

typedef struct {
    signed char q[0x18];
    unsigned int kind;
    unsigned short w;
    unsigned short h;
} T314ab0;
typedef struct {
    T314ab0 *t;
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
} S314ab0;
typedef struct {
    unsigned short n;
    short x;
    short y;
    signed char q6[2];
    float z;
    unsigned short kC;
    unsigned short kE;
    unsigned short w;
    unsigned short h;
    unsigned char k14;
    signed char q15[3];
    float sx;
    float sy;
    unsigned int k20;
    int k24;
    signed char q28[12];
    int k34;
    signed char q38[12];
    float cx;
    float cy;
    signed char q4C[12];
    int ang;
} O314ab0;
typedef struct {
    int a;
    unsigned int b;
    T314ab0 *t;
} E314ab0;
void gfx_queueSpriteEntry(E314ab0 **, O314ab0 *, float, float, float);
void gfx_drawSpriteEntryCallback(void);
void gfx_drawSpriteEntryRotatedCallback(void);
void gfx_drawSpriteEntryPalettedCallback(void);
void gfx_drawSpriteEntryPagedCallback(void);
void gfx_drawSpriteEntryWideCallback(void);
void gfx_drawSpriteEntryWideCachedCallback(void);
void gfx_drawSpriteEntryRotatedPagedCallback(void);

extern S314ab0 g_1da4df0[400];
/* gfx_queueSpriteEntry 0x314AB0, 752 bytes */
/* desc: Culls one sprite record against the screen and appends it to the sprite draw queue with the draw handler for its texture
 * size, format and angle. */
void gfx_queueSpriteEntry(E314ab0 **l, O314ab0 *o, float px, float py, float pz)
{
    int x = ((int)px) + o->x;
    int y = ((int)py) + o->y;
    int r0;
    int b0;
    int x2;
    int y2;
    int w;
    int h;
    S314ab0 *e;
    T314ab0 *t;
    unsigned int kk;
    w = o->w;
    h = o->h;
    x2 = x + ((int)o->cx);
    y2 = y + ((int)o->cy);
    r0 = x + w;
    b0 = y + h;
    if ((x > 640) || (r0 < 0)) {
        return;
    }
    if ((y > 480) || (b0 < 0)) {
        return;
    }
    if (g_1da29e0 >= 400) {
        *((int *)1) = 1;
    }
    t = (*l)[o->n].t;
    e = &g_1da4df0[g_1da29e0++];
    e->z = ((unsigned int)((o->z + pz) * 1000.0f)) + 0x80000000;
    e->t = t;
    t = e->t;
    e->k4 = 0;
    e->x = x2;
    e->y = y2;
    e->k18 = x2 - x;
    e->k1C = y2 - y;
    e->k20 = o->k14;
    e->k24 = o->kC;
    e->k28 = o->kE;
    e->w = w;
    e->h = h;
    e->k8 = o->k24;
    e->kC = o->k34;
    e->sx = o->sx;
    e->sy = o->sy;
    e->ang = o->ang;
    e->fn = gfx_drawSpriteEntryCallback;
    if (e->ang) {
        e->fn = gfx_drawSpriteEntryRotatedCallback;
    }
    if ((t->w > 0x100) || (t->h > 0x100)) {
        e->fn = gfx_drawSpriteEntryPagedCallback;
        kk = *((unsigned char *)(&t->kind));
        if ((t->w == 0x400) && (kk != 2)) {
            e->fn = gfx_drawSpriteEntryWideCallback;
            if ((g_sceneId == 0x303) || (g_sceneId == 0x102)) {
                e->fn = gfx_drawSpriteEntryWideCachedCallback;
            }
        }
        if (e->ang) {
            e->fn = gfx_drawSpriteEntryRotatedPagedCallback;
        }
    }
    if ((t->kind & 0xFF00) == 0x700) {
        if ((t->w >= 257) || (t->h > 0x100)) {
            *((int *)1) = 1;
        }
        e->k4 = g_1da4380[o->n];
        e->fn = gfx_drawSpriteEntryPalettedCallback;
    }
}
