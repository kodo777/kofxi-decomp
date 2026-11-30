#include "symbols.h"

/* stage_updateEffects 0x151A70, 128 bytes */
/* desc: Per-frame stage effects: applies dirty fade colours, draws the full-screen overlay if flagged and updates the screen
 * shake. */
void stage_updateEffects(void)
{
    if (g_92f348 & 1) {
        if (!(g_92f348 & 2)) {
            stage_applyFadeColors();
        }
        g_92f348 &= 0xFFFE;
    }
    if (g_92f348 & 8) {
        stage_drawScreenOverlay();
    }
    stage_updateShake();
}
