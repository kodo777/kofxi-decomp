#include "symbols.h"

typedef struct FxEnt {
    short a, b, c, pad;
    float f0;
    short d, e, f, g;
    unsigned char h, i;
    short pad2;
    float f1, f2;
    unsigned short j, k;
    int l, m, n, o;
    int z[11];
} FxEnt;

typedef struct FxPool {
    int count;
    FxEnt *ents;
} FxPool;

/* gfx_addSpriteEntry 0x13ADF0, 208 bytes */
/* desc: Fills the next entry of a sprite list from the arguments and increments its count. */
void gfx_addSpriteEntry(FxPool *p, short a, short b, short c, float f0, short d, short e, short f, short g,
                  unsigned short s0, unsigned short s8, unsigned char s10, float f1, float f2,
                  unsigned short s18, unsigned short s20, int i28, int i30, int i38, int i40)
{
    FxEnt *x = &p->ents[p->count];
    x->a = a;
    x->b = b;
    x->c = c;
    x->f0 = f0;
    x->d = d;
    x->e = e;
    x->f = f;
    x->g = g;
    x->h = s0 | (s8 << 1);
    x->i = s10;
    x->f1 = f1;
    x->f2 = f2;
    x->j = s18;
    x->k = s20;
    x->l = i28;
    x->m = i30;
    x->n = i38;
    x->o = i40;
    x->z[0] = 0; x->z[1] = 0; x->z[2] = 0; x->z[3] = 0; x->z[4] = 0; x->z[5] = 0;
    x->z[6] = 0; x->z[7] = 0; x->z[8] = 0; x->z[9] = 0; x->z[10] = 0;    p->count++;
}
