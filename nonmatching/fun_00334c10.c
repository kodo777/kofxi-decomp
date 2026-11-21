/* NON-MATCHING best attempt: best 94.2%: target copies c (a2) lazily per branch (s0 in zero branch, s1 elsewhere), p in bnez delay slot; ours hoists both to prologue. Tried (earlier) nested/early-return/local copy per branch; (parked tier) static inline digits helper (p,c,v) for all 3 branches, sign calls f(sign,p,c) passing p/c through, unsigned c helper param: all identical 94.2% (CW copy-propagates inline params). Untried: c as a separate param web via reassignment, switch on n, different param types for n */
#include "symbols.h"

extern void FUN_00302ae0();
extern char g_3d1b10[];
extern unsigned char g_3d1e58[];
extern char g_3d2160[];
extern char g_3d216c[];

static inline void FUN_00334c10_digits(int p, unsigned int c, int v)
{
    FUN_00302ae0(g_3d1b10 + g_3d1e58[v / 10] * 12, p + 32, c);
    FUN_00302ae0(g_3d1b10 + g_3d1e58[v % 10] * 12, p + 56, c);
}

/* FUN_00334c10 0x334C10, 496 bytes */
void FUN_00334c10(signed char n, int p, int c)
{
    int v = n;
    if (v == 0) {
        FUN_00334c10_digits(p, c, 0);
    } else if (v > 0) {
        FUN_00302ae0(g_3d2160, p, c);
        FUN_00334c10_digits(p, c, v);
    } else {
        FUN_00302ae0(g_3d216c, p, c);
        FUN_00334c10_digits(p, c, -v);
    }
}
