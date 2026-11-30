#include "symbols.h"

/* scene_GalleryIsEntryUnlocked 0x3416C0, 96 bytes */
/* desc: Returns whether the gallery entry with an absolute index is unlocked in the current category. */
int scene_GalleryIsEntryUnlocked(int a)
{
    int m = g_1ddea78;
    if (m == 0) {
        return g_9bec90[a];
    }
    if (m == 1) {
        return 1;
    }
    if (m == 2) {
        return g_9becb8[a];
    }
}
