#include "symbols.h"

typedef struct { float a, b; unsigned short c, d; } Src152e00;
typedef struct { float x, y, z, w, v; unsigned char p, q, r, s; } Dst152e00;

/* FUN_00152e00 0x152E00, 224 bytes */
#pragma push
#pragma opt_dead_assignments off
int FUN_00152e00(void)
{
    unsigned short *p = (unsigned short *)stage_getParamSection(7);
    unsigned short n = *p;
    Src152e00 *src = (Src152e00 *)(p + 1);
    int i;
    unsigned short c, d;
    g_92f120 = n;
    for (i = 0; i < g_92f120; i++) {
        Dst152e00 *dst = &((Dst152e00 *)g_92f130)[i];
        float *f = (float *)src;
        unsigned short *h;
        h = (unsigned short *)(f + 2);
        dst->x = src->a;
        dst->y = src->b;
        c = src->c;
        dst->z = (float)(c & 0x7fff);
        dst->r = (c >> 15) & 1;
        d = src->d;
        src = (Src152e00 *)(h + 2);
        dst->v = 0.01f * (float)(d & 0xff);
        dst->w = 0.01f * (float)((d >> 8) & 0xff);
        dst->p = 0;
        dst->q = 0;
    }
    return 0;
}
#pragma pop
