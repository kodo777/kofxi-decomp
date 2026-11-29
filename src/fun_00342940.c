#include "symbols.h"

/* scene_GalleryIsAllUnlocked 0x342940, 112 bytes */
/* desc: Returns 1 when every entry in the gallery unlock table is marked unlocked. */
int scene_GalleryIsAllUnlocked(void)
{
    int i;
    for (i = 0; i < 40; i++) {
        if (g_9bec90[i] != 0xFF) return 0;
    }
    for (i = 0; i < 34; i++) {
        if (g_9bec90[40 + i] != 0xFF) return 0;
    }
    return 1;
}
