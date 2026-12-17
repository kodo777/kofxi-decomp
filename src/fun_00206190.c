/* symbols.h declares these with other types; this attempt keeps its own (scripts/nmref.sh: SAME) */
#define FUN_00206190 FUN_00206190_symbols_h
#include "symbols.h"
#undef FUN_00206190

static inline signed char clamp5(signed char c, int d)
{
    int v = c + d;
    return v < 0 ? 0 : v > 31 ? 31 : v;
}

/* FUN_00206190 0x206190, 304 bytes */
#pragma push
#pragma opt_dead_assignments off
void FUN_00206190(unsigned short *src, unsigned short *dst, int dr, int dg, int db)
{
    int i;
    unsigned short *s = src + 1;
    unsigned short *d = dst + 1;
    i = 1;
    do {
        unsigned short c = *s;
        signed char r = (c & 0x7c00) >> 10;
        signed char g = (c & 0x3e0) >> 5;
        signed char b = c & 0x1f;
        r = clamp5(r, dr);
        g = clamp5(g, dg);
        b = clamp5(b, db);
        i++;
        s++;
        *d = r << 10;
        *d |= (g << 5) & 0xffff;
        *d |= b;
        d++;
    } while (i < 16);
}
#pragma pop
