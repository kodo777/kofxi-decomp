#include "symbols.h"

typedef struct {
    int x0;
    int x1;
    int x2;
    int x3;
    int y0;
    int y1;
    int y2;
    int y3;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    int g;
    unsigned char h0;
    unsigned char h1;
    unsigned char h2;
    unsigned char h3;
    int i;
} RectEnt;
extern int g_1cb0c68;
extern RectEnt g_1cb0d00[];

/* gfx_queueUiQuad 0x302EA0, 176 bytes */
/* desc: Appends one textured quad (position, depth, size, source rectangle, alpha and flags) to the UI quad queue. */
void gfx_queueUiQuad(int a0, int a1, int a2, int a3, int t0, int t1, int t2, int t3, int s0, unsigned char s1, int s2, unsigned char s3)
{
    RectEnt *p = &g_1cb0d00[g_1cb0c68];
    int x1 = a0 + a3;
    int y1 = a1 + t0;
    p->x1 = a0; p->x0 = a0;
    p->x3 = x1; p->x2 = x1;
    p->y2 = a1; p->y0 = a1;
    p->y3 = y1; p->y1 = y1;
    p->a = a3; p->b = t0; p->c = t1; p->d = t2; p->e = t3;
    p->f = s0; p->g = a2;
    p->h1 = s3; p->h0 = s3;
    p->i = s2;
    p->h2 = s1;
    g_1cb0c68 += 1;
}
