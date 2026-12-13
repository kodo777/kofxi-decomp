/* NON-MATCHING best attempt: best 94.2%: target copies c (a2) lazily per branch (s0 in zero branch, s1 elsewhere), p in bnez delay slot; ours hoists both to prologue. Tried (earlier) nested/early-return/local copy per branch, static inline digits helper, f(sign,p,c) passthrough, unsigned c; (parked phase 2) optsweep pragma opt_repositioncode on with plain 3-branch body: 58.7% (zero branch moved to end, worse); sign call and zero-branch first call with fewer args (no c/p passthrough): identical 94.2%; zero branch 'v = c' reusing n's variable to force s0: identical 94.2% (copy-propagated). Untried: switch on n, different param types for n, c as global/volatile local [2026-12-13: every gfx_drawUiPart call has its three arguments (p, c were passed through; census; score unchanged)] */
#include "symbols.h"

extern void gfx_drawUiPart(void *, int, int);
extern char g_3d1b10[];
extern unsigned char g_3d1e58[];
extern char g_3d2160[];
extern char g_3d216c[];

/* FUN_00334c10 0x334C10, 496 bytes */
void FUN_00334c10(signed char n, int p, int c)
{
    int v = n;
    if (v == 0) {
        v = c;
        gfx_drawUiPart(g_3d1b10 + g_3d1e58[0] * 12, p + 32, c);
        gfx_drawUiPart(g_3d1b10 + g_3d1e58[0] * 12, p + 56, v);
    } else if (v > 0) {
        gfx_drawUiPart(g_3d2160, p, c);
        gfx_drawUiPart(g_3d1b10 + g_3d1e58[v / 10] * 12, p + 32, c);
        gfx_drawUiPart(g_3d1b10 + g_3d1e58[v % 10] * 12, p + 56, c);
    } else {
        gfx_drawUiPart(g_3d216c, p, c);
        v = -v;
        gfx_drawUiPart(g_3d1b10 + g_3d1e58[v / 10] * 12, p + 32, c);
        gfx_drawUiPart(g_3d1b10 + g_3d1e58[v % 10] * 12, p + 56, c);
    }
}
