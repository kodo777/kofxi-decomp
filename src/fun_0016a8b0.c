#include "symbols.h"

typedef struct {
    short a0, b0, c0, d0;
    int e0, f0, g0;
    short h0;
    short a1, b1, c1, d1;
    int e1, f1, g1;
    short h1;
    short pad;
} S16a8b0;
extern S16a8b0 g_3630e0[];

/* desc: Creates the two slide box tasks described by one table entry. */
void gfx_createSlideBoxPair(unsigned char idx, int arg)
{
    S16a8b0 *p = &g_3630e0[idx];
    gfx_createSlideBoxTask(p->a0, p->b0, p->c0, p->d0, p->e0, p->f0, p->g0, p->h0, arg);
    gfx_createSlideBoxTask(p->a1, p->b1, p->c1, p->d1, p->e1, p->f1, p->g1, p->h1, arg);
}
