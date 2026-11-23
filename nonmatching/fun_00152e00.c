/* NON-MATCHING best attempt: best 89.0% (objdiff; old 75% figure was a different metric): register shift by one = target keeps a separate nx=src+8 (a2) live then src=nx+4; ours folds to src+=0xc unless nx is used for loads. Walking f=(float*)src; h=(u16*)(f+2) with loads via h gives the target mapping (dst=a3 i=$8 src=$9, 86.4%) but the 2nd lhu goes off h (0x2(a1)) instead of 0xa(src) and andi n&0xff stays before the dst lui; loads via src fields + h only for advance -> folded again (89%). Untried: volatile/register on nx, n&0xff as a local computed after dst setup, unsigned char n */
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
        } while (i < (n & 0xff));
    }
    return 0;
}
