/* NON-MATCHING best attempt: best 94.1%: #pragma push/opt_dead_assignments off/pop (optsweep hint) on the h-walk attempt gives the target nx=src+8 (a2), src=nx+4 shape, 224 bytes, 89->94.1%. Left: only registers, plus the loop limit andi n&0xff is scheduled before the dst lui/addiu (ours a2) where the target has it after them (v1). That shifts nx a2->a1 and temps a0/a1->v1/a0. Tried: unsigned char n with i<n (88.1%, drops the g_92f120 reload); cnt=n&0xff local assigned after dst setup (same 94.1%, no change). Register-only now -> permuter candidate. Untried: volatile/register on nx, opt_common_subs off as well, static inline loop body */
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
    int cnt;
    Dst152e00 *dst;
    unsigned short c, d;
    g_92f120 = n;
    i = 0;
    if (g_92f120 > 0) {
        dst = (Dst152e00 *)g_92f130;
        cnt = n & 0xff;
        do {
            float *f = (float *)src;
            unsigned short *h;
            i++;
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
            dst++;
        } while (i < cnt);
    }
    return 0;
}
#pragma pop
