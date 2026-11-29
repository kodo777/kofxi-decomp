#include "symbols.h"

extern signed char g_1dcf2a0;

/* scene_HowToLoop 0x3298D0, 80 bytes */
/* desc: Per-frame state of the how-to scene that waits for its director to set the done flag. */
void scene_HowToLoop(int a)
{
    if (g_1dcf2a0 != 0) {
        side_setReady();
        scene_change(scene_HowToExit, a);
    }
}
