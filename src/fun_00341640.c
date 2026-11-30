#include "symbols.h"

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
}
