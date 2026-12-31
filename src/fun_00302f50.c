/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define math_sinDeg math_sinDeg_shared_h
#define math_cosDeg math_cosDeg_shared_h
#include "symbols.h"
#undef math_sinDeg
#undef math_cosDeg

typedef struct {
    int x[4];
    int y[4];
    int w;
    int h;
    int a;
    int b;
    int c;
    int d;
    int z;
    unsigned char r;
    unsigned char g;
    unsigned char m;
    char k;
    int e;
} Q302f50;
extern Q302f50 g_1cb0d00[];
extern int g_1cb0c68;
float math_sinDeg(int);
float math_cosDeg(int);
void gfx_queueUiQuadRotated(int, int, int, unsigned int, unsigned int, int, int, int, int, unsigned char, int, unsigned char, int);

#ifdef __MWERKS__
/* dead-stripped stand-in: the original file compiled double code before this function, which changes its register allocation;
 * the linker dropped it as unreferenced (scripts/dstrip.py, docs/TOOLS.md "Dead-stripped functions") */
static int dstrip_isNegative(double x)
{
    return x < 0;
}
#endif

/* gfx_queueUiQuadRotated 0x302F50, 544 bytes */
/* desc: Appends one textured quad to the UI quad queue with its corners rotated about the centre by an angle in degrees. */
void gfx_queueUiQuadRotated(int x, int y, int z, unsigned int w, unsigned int h, int a, int b, int c, int d, unsigned char m,
                   int e, unsigned char r, int ang)
{
    Q302f50 *q = g_1cb0d00 + g_1cb0c68;
    int i;
    int cx;
    unsigned int cy;
    float s;
    float n;
    cx = x;
    cy = y;
    q->x[1] = cx;
    q->x[0] = q->x[1];
    q->x[2] = (q->x[3] = x + w);
    q->y[0] = (q->y[2] = cy);
    q->y[1] = (q->y[3] = y + h);
    cx = x + (w / 2);
    cy = y + (h / 2);
    s = math_sinDeg(ang);
    n = math_cosDeg(ang);
    for (i = 0; i < 4; i++) {
        int px;
        int py;
        q->x[i] -= cx;
        q->y[i] -= cy;
        px = q->x[i];
        py = q->y[i];
        q->x[i] = (int)(((px * n) - (py * s)) + 0.5);
        q->y[i] = (int)(((px * s) + (py * n)) + 0.5);
        q->x[i] += (unsigned int)cx;
        q->y[i] += cy;
    }
    q->w = w;
    q->h = h;
    q->a = a;
    q->b = b;
    q->c = c;
    q->d = d;
    g_1cb0c68++;
    q->z = z;
    q->r = (q->g = r);
    q->e = e;
    q->m = m;
}
