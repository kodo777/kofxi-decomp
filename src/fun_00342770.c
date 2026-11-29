#include "symbols.h"

extern unsigned char g_9bda50;

/* scene_GalleryUnlockOpponentChara 0x342770, 144 bytes */
/* desc: In game mode 6, marks the opposing side's first character as unlocked in the gallery table and flags a save. */
void scene_GalleryUnlockOpponentChara(void)
{
    signed char v;

    if (g_gameMode == 6) {
        v = g_sides[g_9bda50 ^ 1].member[0].m01;
        if (v < 40) {
            if (g_9bec90[v] != 0xFF) {
                g_9bec90[v] = 0xFF;
                g_9e9718 |= 0x4000;
            }
        }
    }
}
