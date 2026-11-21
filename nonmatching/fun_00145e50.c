/* NON-MATCHING best attempt: best 94.8%: int x,y = *(short*) with (short)(x +/- ...) casts fixes size (360 B, was 93.0%); only reg alloc/load order left: target lbu fl->a1 first then lh x->a0, y->v1; ours lh x->v1, y->a1 then lbu fl->a0. Local order (fl first/last) and no fl local (p[140] twice) give identical code. Try: struct view of p, permuter. */
#include "symbols.h"

extern char *FUN_00142270(char *obj);
extern void FUN_00142bb0(char *a, int b);

/* FUN_00145e50 0x145E50, 368 bytes */
int FUN_00145e50(int unused, char *obj, int arg)
{
    unsigned char *p = (unsigned char *)FUN_00142270(obj);
    int x = *(short *)p;
    int y = *(short *)(p + 2);
    if (p[140] & 2)
        x = (short)(x + *(short *)(obj + 132) * *(float *)(obj + 144));
    else
        x = (short)(x - *(short *)(obj + 132) * *(float *)(obj + 144));
    if (p[140] & 1)
        y = (short)(y + *(short *)(obj + 134) * *(float *)(obj + 148));
    else
        y = (short)(y - *(short *)(obj + 134) * *(float *)(obj + 148));
    *(short *)(obj + 136) = x;
    *(short *)(obj + 138) = y;
    FUN_00142bb0(obj, arg);
    return 0;
}
