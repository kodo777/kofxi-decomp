/* NON-MATCHING best attempt: best 93.0%: target does lbu then lh x(a0), lh y(v1) up front and keeps x in a0 (sign-extended in-branch); ours hoists both lh before lbu (v1/a1) and extends x late (extra dsll32 in delay slot). Tried: local order (fl first/last), p as short* /char*, separate a/b temps, float temps, += */
#include "symbols.h"

extern char *FUN_00142270(char *obj);
extern void FUN_00142bb0(char *a, int b);

/* FUN_00145e50 0x145E50, 368 bytes */
int FUN_00145e50(int unused, char *obj, int arg)
{
    char *p = FUN_00142270(obj);
    unsigned char fl = p[140];
    short x = *(short *)p;
    short y = *(short *)(p + 2);
    if (fl & 2)
        x = x + *(short *)(obj + 132) * *(float *)(obj + 144);
    else
        x = x - *(short *)(obj + 132) * *(float *)(obj + 144);
    if (fl & 1)
        y = y + *(short *)(obj + 134) * *(float *)(obj + 148);
    else
        y = y - *(short *)(obj + 134) * *(float *)(obj + 148);
    *(short *)(obj + 136) = x;
    *(short *)(obj + 138) = y;
    FUN_00142bb0(obj, arg);
    return 0;
}
