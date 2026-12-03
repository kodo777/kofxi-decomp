#include "symbols.h"

extern unsigned char g_1dcf060;
extern short g_1dcf068;

/* fun_00328eb0 0x328EB0, 96 bytes */
/* desc: Per-frame state of scene_GameOver that counts frames until its director sets the done flag. */
void scene_GameOverLoop(int a)
{
    if (g_1dcf060 != 0) {
        side_setReady();
        scene_change(scene_GameOverReleaseExit, a);
    }
    g_1dcf068 = g_1dcf068 + 1;
}
