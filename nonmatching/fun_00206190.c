/* NON-MATCHING best attempt: best 76.6%: size now matches (296 bytes) with inline clamp5(signed char c, int d){int v=c+d; return v<0?0:v>=32?31:v;} - the nested ternary gives the target's extra 'b' after each clamp (69.6->76.6). Remaining: scheduling/regs: ours extracts b (andi 0x1f) first, target r,g first then b; target slti into at, ours into t2; loop counter/pointer increments placed later. Extraction inside the call args was worse (70.1%). Next: declaration order of r/g/b, s++/d++ placement, int c instead of unsigned short */
/* symbols.h declares these with other types; this attempt keeps its own (scripts/nmref.sh: SAME) */
#define FUN_00206190 FUN_00206190_symbols_h
#include "symbols.h"
#undef FUN_00206190

static inline signed char clamp5(signed char c, int d)
{
    int v = c + d;
    return v < 0 ? 0 : v >= 32 ? 31 : v;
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
        r = clamp5(r, dr);
        g = clamp5(g, dg);
        b = clamp5(b, db);
        s++;
        *d = r << 10;
        *d |= (g << 5) & 0xffff;
        *d |= b;
        d++;
    }
}
