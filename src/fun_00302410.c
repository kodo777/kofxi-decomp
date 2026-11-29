#include "symbols.h"

struct Spr {
    int x0, x1, x2, x3;
    int y0, y1, y2, y3;
    int pad20, pad24;
    int X, Y, dx, dy, z;
    unsigned char pad3c, flags, alpha;
};

#define G (*(struct GsQ **)&g_1cc2480)

#define SEG1(x, y) \
    w = (G += 1); w->a = (x); \
    G->b = (y); \
    G->c = 0; \
    G->d = 0;

#define SEG2 \
    w = (G += 1); w->a = 128; \
    G->b = 128; \
    G->c = 128; \
    G->d = s->alpha;

#define SEG3(xv, yv) \
    w = (G += 1); w->a = (xv) * 16 + 0x6C00; \
    if (g_9cb280 != 0) { \
        v = (yv) * 16 + 0x7200; \
        v -= 0x8000; \
        v = (v * 0x1C0 / 480 + 0x8000) & ~0xF; \
    } else \
        v = (yv) * 16 + 0x7200; \
    G->b = v; \
    G->c = s->z; \
    G->d = 0;

/* desc: Builds the GS packet for one queued quad from its texture flags, position, size and four corners. */
void gfx_buildUiQuadPacket(struct Spr *s)
{
    struct GsQ *w;
    unsigned long long *q;
    unsigned long long *p;
    unsigned fl;
    int t, v;

    p = (unsigned long long *)G;
    p[0] = 0x1000000000000004ULL;
    p[1] = 14;
    p[2] = 0;
    p[3] = 63;
    q = (unsigned long long *)(G += 2);
    fl = s->flags;
    if (fl & 0x10) {
        *q = 0x2007D0066932B480ULL;
    } else if (fl & 0x20) {
        *q = 0x2007D005DD313480ULL;
    } else {
        t = fl & 0xF;
        *q = (0x61310000ULL | (6ULL << 32))
           | (long long)((t << 9) + 0x3480)
           | ((long long)(t * 4 + 0x3E80) << 37)
           | (0x20000000ULL << 32);
    }
    p = (unsigned long long *)G;
    p[1] = 6;
    p[2] = 0;
    p[3] = 0x14;
    p[4] = 5;
    p[5] = 8;
    p[6] = 0xC0AA400000008001ULL;
    p[7] = 0x513513513513ULL;
    w = (G += 4); w->a = s->X * 16 + 8;
    G->b = s->Y * 16 + 8;
    G->c = 0;
    G->d = 0;
    SEG2
    SEG3(s->x0, s->y0)
    SEG1(s->X * 16 + 8, (s->Y + s->dy) * 16)
    SEG2
    SEG3(s->x1, s->y1)
    SEG1((s->X + s->dx) * 16, s->Y * 16 + 8)
    SEG2
    SEG3(s->x2, s->y2)
    SEG1((s->X + s->dx) * 16, (s->Y + s->dy) * 16)
    SEG2
    SEG3(s->x3, s->y3)
    G += 1;
}
