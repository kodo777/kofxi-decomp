#include "symbols.h"
#include "port.h"

/* scene_GalleryIsPageSlotUnlocked 0x341640, 128 bytes */
/* desc: Returns whether the entry at a slot of the current gallery page is unlocked. */
int scene_GalleryIsPageSlotUnlocked(int a)
{
    int m = g_1ddea78;
    if (m == 0) {
        return g_9bec90[g_1ddea64 * 18 + a];
    } else if (m == 1) {
        return 1;
    } else if (m == 2) {
        return g_9becb8[g_1ddea64 * 9 + a];
    }
    /* port: unreachable: the gallery mode g_1ddea78 (BSS, 0 at boot) is only set from the gallery menu cursor in
     * 0x33E400 case 3, which sees 0..2 (item 3 of the 4 exits through step 4) */
    PORT_FIX(__builtin_trap();)
}
