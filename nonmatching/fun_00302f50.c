/* NON-MATCHING best attempt: best 99.0%: retry 2026-12-15: explain/colorsolve: ox/oy are code-generator temps (n58/n60, single-def webs) numbered after the loop pointer (user var p n42, or @34 strength-reduced temp with an index loop), so the pointer colours last -> s5; target needs ox/oy created before the pointer (ox s5, oy s4, ptr s3). Tried: index loop q->x[i] (ptr becomes @34, same 99.0); 'ox = w>>1; ox += x' (still temp, 98.8); inline x+(w>>1) in the loop, no ox/oy (worse, recomputed); pragma opt_propagation off (much worse); opt_common_subs off (84.1%); static inline quad_rotate(ox,oy,p,s,c) helper (83.4%, ox/oy computed after the calls). Untried: make ox/oy multi-def webs that stay var nodes (e.g. conditional/loop-carried assignment), ptr to y half (p=q->y, p[-4]), do-while; tail temp a2 vs a0 unexplained */
#include "symbols.h"
#include "perm.h"

extern float math_cosDeg(int a);

typedef struct Quad {
    int x[4];
    int y[4];
    int w, h, p5, p6, p7, p8, p2;
    unsigned char b3c, b3d, b3e;
    int p10;
} Quad;

extern Quad g_1cb0d00[];
extern int g_1cb0c68;

/* FUN_00302f50 0x302F50, 544 bytes */
void FUN_00302f50(int x, int y, int p2, unsigned w, unsigned h, int p5, int p6, int p7,
                  int p8, unsigned char p9, int p10, unsigned char p11, int ang)
{
    Quad *q;
    int i;
    int *p;
    int ox, oy;
    float s, c;

    q = &g_1cb0d00[g_1cb0c68];
    q->x[0] = q->x[1] = x;
    q->x[2] = q->x[3] = x + w;
    q->y[0] = q->y[2] = y;
    q->y[1] = q->y[3] = y + h;
    /* PERM region: ox/oy temps must be created before the loop pointer (target ox s5, oy s4, ptr s3) */
    PERM_RANDOMIZE(
    ox = x + (w >> 1);
    oy = y + (h >> 1);
    s = math_sinDeg(ang);
    c = math_cosDeg(ang);
    for (i = 0, p = q->x; i < 4; i++, p++) {
        int a, b;
        p[0] -= ox;
        b = p[4] - oy;
        p[4] = b;
        a = p[0];
        p[0] = (unsigned)(a * c - b * s + 0.5);
        p[4] = (unsigned)(a * s + b * c + 0.5);
        p[0] += ox;
        p[4] += oy;
    }
    )
    q->w = w;
    q->h = h;
    q->p5 = p5;
    q->p6 = p6;
    q->p7 = p7;
    q->p8 = p8;
    g_1cb0c68++;
    q->p2 = p2;
    q->b3d = p11;
    q->b3c = p11;
    q->p10 = p10;
    q->b3e = p9;
}
