/* NON-MATCHING best attempt: best 85.0%: GS packet builder via volatile ptr g_1cc2480 (struct GsQ); structure matches but regalloc differs (target uses 1 s-reg, hoists all lui g_1cc2480 per quad; ours uses s0-s2, +8 bytes). Tried macro SEG1/2/3, OR order of head constant, local decl order */
#include "symbols.h"

struct Spr {
    int x0, x1, x2, x3;
    int y0, y1, y2, y3;
    int pad20, pad24;
    int X, Y, dx, dy, z;
    unsigned char pad3c, flags, alpha;
};

#define SEG1(x, y) \
    (g_1cc2480 += 1)->a = (x); \
    g_1cc2480->b = (y); \
    g_1cc2480->c = 0; \
    g_1cc2480->d = 0;

#define SEG2 \
    (g_1cc2480 += 1)->a = 128; \
    g_1cc2480->b = 128; \
    g_1cc2480->c = 128; \
    g_1cc2480->d = s->alpha;

#define SEG3(xv, yv) \
    (g_1cc2480 += 1)->a = (xv) * 16 + 0x6C00; \
    if (g_9cb280 != 0) { \
        v = (yv) * 16 + 0x7200; \
        v -= 0x8000; \
        v = (v * 0x1C0 / 480 + 0x8000) & ~0xF; \
    } else \
        v = (yv) * 16 + 0x7200; \
    g_1cc2480->b = v; \
    g_1cc2480->c = s->z; \
    g_1cc2480->d = 0;

void FUN_00302410(struct Spr *s)
{
    unsigned long long a1;
    unsigned long long *q;
    unsigned long long *p;
    unsigned fl;
    int t, v;

    p = (unsigned long long *)g_1cc2480;
    p[0] = 0x1000000000000004ULL;
    p[1] = 14;
    p[2] = 0;
    p[3] = 63;
    q = (unsigned long long *)(g_1cc2480 += 2);
    fl = s->flags;
    if (fl & 0x10) {
        a1 = 0x2007D0066932B480ULL;
    } else if (fl & 0x20) {
        a1 = 0x2007D005DD313480ULL;
    } else {
        t = fl & 0xF;
        a1 = (0x61310000ULL | (6ULL << 32))
           | (long long)((t << 9) + 0x3480)
           | ((long long)(t * 4 + 0x3E80) << 37)
           | (0x20000000ULL << 32);
    }
    *q = a1;
    p = (unsigned long long *)g_1cc2480;
    p[1] = 6;
    p[2] = 0;
    p[3] = 0x14;
    p[4] = 5;
    p[5] = 8;
    p[6] = 0xC0AA400000008001ULL;
    p[7] = 0x513513513513ULL;
    (g_1cc2480 += 4)->a = s->X * 16 + 8;
    g_1cc2480->b = s->Y * 16 + 8;
    g_1cc2480->c = 0;
    g_1cc2480->d = 0;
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
    g_1cc2480 += 1;
}
