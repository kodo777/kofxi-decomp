#include "symbols.h"

/* scene_GalleryUnlockAll 0x3428A0, 160 bytes */
/* desc: Marks every entry in both parts of the gallery unlock table as unlocked and flags a save. */
void scene_GalleryUnlockAll(void)
{
    int i;
    unsigned char *p;
    unsigned char *q;

    p = g_9bec90;
    for (i = 0; i < 40; i++) {
        if (*p != 0xFF) {
            *p = 0xFF;
            g_9e9718 |= 0x4000;
        }
        p++;
    }
    q = g_9bec90;
    for (i = 0; i < 34; i++) {
        if (q[40] != 0xFF) {
            q[40] = 0xFF;
            g_9e9718 |= 0x8000;
        }
        q++;
    }
}
