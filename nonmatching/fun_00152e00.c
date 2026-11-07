/* NON-MATCHING best attempt: best ~75%: instruction count/order close but register allocation differs (ours dst=a2 src=a4 i=a3 vs target dst=a3 src=t1 i=t0; target hoists andi v1,n,0xff after the float const load, no trailing nop); tried locals for c/d, saved n, two-step ptr advance, decl order, dst inside/outside if */
#include "symbols.h"

typedef struct { float a, b; unsigned short c, d; } Src152e00;
typedef struct { float x, y, z, w, v; unsigned char p, q, r, s; } Dst152e00;

/* FUN_00152e00 0x152E00, 224 bytes */
int FUN_00152e00(void)
{
    unsigned short *p = (unsigned short *)FUN_00152ae0(7);
    unsigned short n = *p;
    Src152e00 *src = (Src152e00 *)(p + 1);
    int i;
    Dst152e00 *dst;
    unsigned short c, d;
    g_92f120 = n;
    i = 0;
    if (g_92f120 > 0) {
        dst = (Dst152e00 *)g_92f130;
        do {
            char *nx = (char *)src + 8;
            i++;
            dst->x = src->a;
            dst->y = src->b;
            c = src->c;
            dst->z = (float)(c & 0x7fff);
            dst->r = (c >> 15) & 1;
            d = src->d;
            src = (Src152e00 *)(nx + 4);
            dst->v = 0.01f * (float)(d & 0xff);
            dst->w = 0.01f * (float)((d >> 8) & 0xff);
            dst->p = 0;
            dst->q = 0;
            dst++;
        } while (i < (n & 0xff));
    }
    return 0;
}
