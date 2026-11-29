#include "symbols.h"

/* fun_00130e70 0x130E70, 112 bytes */
/* desc: clears tasks and changes on to scene_CharaSelect or the alternate scene */
void scene_ModeSetupExit(int p)
{
    g_9bd9d0 = 0xFF;
    scene_resetSystems();
    if (g_settings.flags & 0x40) {
        scene_change(FUN_00329840, p);
        return;
    }
    scene_change(scene_CharaSelect, p);
}
