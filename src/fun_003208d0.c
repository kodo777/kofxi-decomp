#include "symbols.h"

/* scene_GamePlayResetLoadStep 0x3208D0, 48 bytes */
/* desc: Resets the GamePlay staged-load step counter and clears a flag before loading starts. */
void scene_GamePlayResetLoadStep(void)
{
    g_1dc03e0 = 0;
    g_1d4d918 &= ~4;
}
