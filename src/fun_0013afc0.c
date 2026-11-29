#include "symbols.h"
extern unsigned short FUN_00171b30(int a, int b);

/* scene_debugPreGameLoop 0x13AFC0, 80 bytes */
void scene_debugPreGameLoop(int p)
{
    FUN_00175ee0();
    if (FUN_00171b30(0, 2) & 0x100) {
        scene_change(scene_GamePlay, p);
    }
}
