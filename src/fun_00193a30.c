#include "symbols.h"

/* scene_Id30ALoop 0x193A30, 80 bytes */
/* desc: Scene 0x30A main state that waits for the ready flag, then marks the sides ready and switches to the exit state. */
void scene_Id30ALoop(int p)
{
    if (g_9bcf20 != 0) {
        side_setReady();
        scene_change(scene_Id30AExit, p);
    }
}
