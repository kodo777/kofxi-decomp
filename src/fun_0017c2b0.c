#include "symbols.h"

/* scene_NameEntryStepSides 0x17C2B0, 128 bytes */
/* desc: Runs the per-side name entry update for every side with a pending entry. */
void scene_NameEntryStepSides(void)
{
    int i;
    for (i = 0; i < g_9bdaa0; i = (i + 1) & 0xff) {
        if (g_9bda58[i & 0xff] & 3) {
            FUN_0017c4c0(i);
        }
    }
}
