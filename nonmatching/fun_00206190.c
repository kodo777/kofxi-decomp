/* NON-MATCHING best attempt: best 69.6%: 5-bit RGB clamp loop; target double sign-extends g/b (char cast before and after add) and keeps r once; tried int/char temps, inline clamp helper, char params; still 12 bytes short */
/* symbols.h declares these with other types; this attempt keeps its own (scripts/nmref.sh: SAME) */
#define FUN_00206190 FUN_00206190_symbols_h
#include "symbols.h"
#undef FUN_00206190

static inline signed char clamp5(int v)
{
    if (v < 0) v = 0;
    else if (v >= 32) v = 31;
    return v;
}

/* FUN_00206190 0x206190, 304 bytes */
void FUN_00206190(unsigned short *src, unsigned short *dst, int dr, int dg, int db)
{
    int i;
    unsigned short *s = src + 1;
    unsigned short *d = dst + 1;
    for (i = 1; i < 16; i++) {
        unsigned short c = *s;
        signed char r = (c & 0x7c00) >> 10;
        signed char g = (c & 0x3e0) >> 5;
        signed char b = c & 0x1f;
        r = clamp5(r + dr);
        g = clamp5(g + dg);
        b = clamp5(b + db);
        s++;
        *d = r << 10;
        *d |= (g << 5) & 0xffff;
        *d |= b;
        d++;
    }
}
