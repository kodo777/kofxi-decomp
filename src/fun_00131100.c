#include "symbols.h"

extern void scene_gotoNext(int a);

/* fun_00131100 0x131100, 112 bytes */
void scene_CharaSelectExit(int a)
{
    g_9bd9d0 = 0xFF;
    scene_resetSystems();
    menu_charaSelectRelease();
    if (g_gameMode == 0xD) {
        scene_setCurrent((int)s_3515d0);
    } else {
        scene_gotoNext(a);
    }
}
