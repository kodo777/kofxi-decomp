#include "symbols.h"
extern unsigned short pad_getSlotInput(int a, int b);

/* scene_OrderSelectDebugLoop 0x13AFC0, 80 bytes */
/* desc: runs the debug-print selector and changes to scene_GamePlay on a pad press */
void scene_OrderSelectDebugLoop(int p)
{
    scene_debugStageSelect();
    if (pad_getSlotInput(0, 2) & 0x100) {
        scene_change(scene_GamePlay, p);
    }
}
