/* NON-MATCHING best attempt: best 87.9%: optsweep pragma (#pragma push / opt_dead_assignments off / pop) around the function took 76.6% -> 87.9%, same 296 bytes. Remaining: target sign-extends r before g after extraction and sign-extends b after the 'addu r+dr', ours sign-extends g first and b right after its andi; target puts the clamp compare in at (slti at,t2,32) with the clamped value in t2, ours slti into a6 with the value in a7; target i++ comes before the final writes and s++ before 'sll 10', ours both later. Tried: do-while with i++ before the writes (no change, 87.9%); if/return clamp in the inline (74.0%, 332 bytes, worse). Next: clamp on an int temp without the inline, declaration order of r/g/b, s++ folded into c=*s++ */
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
