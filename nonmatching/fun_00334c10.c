/* NON-MATCHING best attempt: best 94.2%: target copies c (a2) into a callee-saved reg lazily per branch (s0 in zero branch, s1 elsewhere) and p in bnez delay slot; ours hoists both copies to prologue. Tried nested/early-return/local copy z per branch, all same or worse */
#include "symbols.h"

extern void FUN_00302ae0();
extern char g_3d1b10[];
extern unsigned char g_3d1e58[];
extern char g_3d2160[];
extern char g_3d216c[];

/* FUN_00334c10 0x334C10, 496 bytes */
void FUN_00334c10(signed char n, int p, int c)
{
    int v = n;
    if (v == 0) {
        FUN_00302ae0(g_3d1b10 + g_3d1e58[0] * 12, p + 32);
        FUN_00302ae0(g_3d1b10 + g_3d1e58[0] * 12, p + 56, c);
    } else if (v > 0) {
        FUN_00302ae0(g_3d2160);
        FUN_00302ae0(g_3d1b10 + g_3d1e58[v / 10] * 12, p + 32, c);
        FUN_00302ae0(g_3d1b10 + g_3d1e58[v % 10] * 12, p + 56, c);
    } else {
        FUN_00302ae0(g_3d216c);
        v = -v;
        FUN_00302ae0(g_3d1b10 + g_3d1e58[v / 10] * 12, p + 32, c);
        FUN_00302ae0(g_3d1b10 + g_3d1e58[v % 10] * 12, p + 56, c);
    }
}
