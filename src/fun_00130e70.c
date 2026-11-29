#include "symbols.h"

/* fun_00130e70 0x130E70, 112 bytes */
void scene_ModeSetupExit(int p)
{
    g_9bd9d0 = 0xFF;
    FUN_00155940();
    if (g_settings.flags & 0x40) {
        scene_change(FUN_00329840, p);
        return;
    }
    scene_change(scene_CharaSelect, p);
}
