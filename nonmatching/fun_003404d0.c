/* NON-MATCHING best attempt: no new gain: invariant expressions for w from z (+0, |0, ^0, &-1, casts, *1, /1, -0, 0+z) all fold to identical 95.3% (424/424); move w=z stays before loop. */
/* NON-MATCHING best attempt: best 95.3% (unchanged): only the w=z copy differs. Target puts move sN,a3 LAST in each loop preheader, after the LICM'd move y and andi a, so it is itself a hoisted loop invariant, not a statement before the loop. Tried this round (all worse): explicit p/q pointer user vars declared before w (colorsolve hint) with inits before the for 82.7% (lui moves above blez); same plus explicit guard and do-while with w=z in the body 92.5% (w copy-propagated, z copied at entry); z used directly 92.2% (entry copy); short z with a short callee param 92.2% (same as int); w=z in the loop body under #pragma opt_propagation off 76.2% (loop shape breaks, 480 bytes). Next: permuter on the 95.3% source, or find an invariant expression of z (a conversion like (int)a for a) that LICM hoists after a's andi */
#include "symbols.h"

extern void gfx_drawUiPart(void *, int, int);

/* FUN_003404d0 0x3404D0, 432 bytes */
void FUN_003404d0(unsigned char a, unsigned char n, int y, int z)
{
    int i;
    int w;

    if (g_1ddea78 == 2) {
        w = z;
        for (i = 0; i < n; i++) {
            if (i == a)
                gfx_drawUiPart(g_3d3830 + g_3d3e98[i] * 12, y + i * 32 - 32, w);
            else
                gfx_drawUiPart(g_3d3830 + g_3d3ea0[i] * 12, y + i * 32 - 32, w);
        }
    } else {
        w = z;
        for (i = 0; i < n; i++) {
            if (i == a)
                gfx_drawUiPart(g_3d3830 + g_3d3e98[i] * 12, y + i * 32, w);
            else
                gfx_drawUiPart(g_3d3830 + g_3d3ea0[i] * 12, y + i * 32, w);
        }
    }
}
