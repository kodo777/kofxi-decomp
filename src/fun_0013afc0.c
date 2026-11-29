#include "symbols.h"
extern unsigned short FUN_00171b30(int a, int b);

/* scene_OrderSelectDebugLoop 0x13AFC0, 80 bytes */
/* desc: runs the debug-print selector and changes to scene_GamePlay on a pad press */
void scene_OrderSelectDebugLoop(int p)
{
    scene_debugStageSelect();
    if (FUN_00171b30(0, 2) & 0x100) {
        scene_change(scene_GamePlay, p);
    }
}
