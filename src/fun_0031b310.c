#include "symbols.h"

#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()

typedef struct {
    float x, y, z;
    int pad0[2];
    int col;
    int pad1;
} SrcVert31b;

typedef struct {
    float x, y, z;
    int col;
} Vert31b;

typedef struct {
    union {
        struct {
            unsigned char *tex;
            unsigned char *pal;
            unsigned int fmt;
            int flip;
            unsigned char copy[0x70];
        } s;
        struct {
            int type;
            Vert31b v[4];
        } p;
        char raw[0x110];
    } u;
    unsigned int key;
    void (*fn)(void *);
} Ent31b;

typedef struct { int count; unsigned int ofs[1]; } Hdr31b;

extern void FUN_00127120(void *d, void *s, int n);
extern void gfx_drawPolygonCallback(void *p);
extern void gfx_drawPalettedQuadCallback(void *p);
extern void gfx_drawDirectColorQuadCallback(void *p);

/* FUN_0031b310 0x31B310, 720 bytes */
void FUN_0031b310(void *p, int flat, int d, int n)
{
    SrcVert31b *src = p;
    unsigned char *data = (unsigned char *)d;
    Ent31b *e;
    unsigned int off;
    unsigned int fmt;

    if (src[0].x < -320.0f && src[3].x < -320.0f) return;
    if (src[0].x > 320.0f && src[3].x > 320.0f) return;
    if (src[0].y < -324.0f && src[3].y < -324.0f) return;
    if (src[0].y > 324.0f && src[3].y > 324.0f) return;

    if (g_1da29e0 >= 400) {
        ((Unal *)0)->v = 1;
    }
    e = (Ent31b *)&g_1da4df0[g_1da29e0++];
    e->key = (unsigned)(1000.0f * src[0].z) + 0x80000000;
    if (!flat) {
        off = ((Hdr31b *)data)->ofs[0];
        e->u.s.tex = data;
        e->u.s.tex = data + (off & 0xffffff);
        e->u.s.flip = (n & 1) ? 2 : 0;
        off = *(unsigned int *)((unsigned char *)(n * 4) + (int)data + 4);
        fmt = off >> 24;
        e->u.s.pal = data;
        e->u.s.pal = data + (off & 0xffffff);
        e->u.s.fmt = fmt;
        FUN_00127120(e->u.s.copy, src, 0x70);
        e->fn = gfx_drawPalettedQuadCallback;
        if (fmt > 1) {
            e->fn = gfx_drawDirectColorQuadCallback;
        }
    } else {
        e->fn = gfx_drawPolygonCallback;
        e->u.p.type = 4;
        e->u.p.v[0].x = 320.0f + src[0].x;
        e->u.p.v[0].y = 240.0f + src[0].y;
        e->u.p.v[0].z = src[0].z;
        e->u.p.v[0].col = src[0].col;
        e->u.p.v[1].x = 320.0f + src[1].x;
        e->u.p.v[1].y = 240.0f + src[1].y;
        e->u.p.v[1].z = src[1].z;
        e->u.p.v[1].col = src[1].col;
        e->u.p.v[2].x = 320.0f + src[2].x;
        e->u.p.v[2].y = 240.0f + src[2].y;
        e->u.p.v[2].z = src[2].z;
        e->u.p.v[2].col = src[2].col;
        e->u.p.v[3].x = 320.0f + src[3].x;
        e->u.p.v[3].y = 240.0f + src[3].y;
        e->u.p.v[3].z = src[3].z;
        e->u.p.v[3].col = src[3].col;
    }
}
