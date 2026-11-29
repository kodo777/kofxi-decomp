/* NON-MATCHING best attempt: best 94.0% (saved if/else + per-branch w): parked retry 3 attempts: (1) z used directly, block-local i: 91.9%, 416 bytes, z hoisted to s5 at entry; (2) else loop as static inline helper(a,n,y,z): byte-identical to (1), inlining transparent; (3) switch (g_1ddea78) { case 2: w=z; loop; break; default: w=z; loop; break; } with function-scope i,w: 92.9%, 432 bytes, BUT gives target's per-path a3 copy after blez and target's i numbering (i=s5 in ==2, s1 in else); its costs are beql+b to case 2 (target bnel to else) and an extra nop in the case-2 b. Next: keep the switch/per-path copy but restore the bnel-to-else layout (e.g. case order default-first, if/else with function-scope i,w, or opt_repositioncode/no_branch_likely pragma) */
#include "symbols.h"

extern void gfx_drawUiPart(void *, int, int);

/* FUN_003404d0 0x3404D0, 432 bytes */
void FUN_003404d0(unsigned char a, unsigned char n, int y, int z)
{
    int i;
    int w;

    switch (g_1ddea78) {
    case 2:
        w = z;
        for (i = 0; i < n; i++) {
            if (i == a)
                gfx_drawUiPart(g_3d3830 + g_3d3e98[i] * 12, y + i * 32 - 32, w);
            else
                gfx_drawUiPart(g_3d3830 + g_3d3ea0[i] * 12, y + i * 32 - 32, w);
        }
        break;
    default:
        w = z;
        for (i = 0; i < n; i++) {
            if (i == a)
                gfx_drawUiPart(g_3d3830 + g_3d3e98[i] * 12, y + i * 32, w);
            else
                gfx_drawUiPart(g_3d3830 + g_3d3ea0[i] * 12, y + i * 32, w);
        }
        break;
    }
}
