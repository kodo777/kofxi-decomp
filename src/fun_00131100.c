#include "symbols.h"

extern void scene_gotoNext(int a);

/* fun_00131100 0x131100, 112 bytes */
/* desc: releases chara select resources and moves to the next scene */
void scene_CharaSelectExit(int a)
{
    g_9bd9d0 = 0xFF;
    scene_resetSystems();
    scene_CharaSelectRelease();
    if (g_gameMode == 0xD) {
        scene_setCurrent((int)s_3515d0);
    } else {
        scene_gotoNext(a);
    }
}
