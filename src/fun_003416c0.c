#include "symbols.h"
#include "port.h"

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
    /* port: unreachable: the gallery mode g_1ddea78 (BSS, 0 at boot) is only set from the gallery menu cursor in
     * 0x33E400 case 3, which sees 0..2 (item 3 of the 4 exits through step 4) */
    PORT_FIX(__builtin_trap();)
}
