#include "symbols.h"

extern void FUN_00155dc0(int a);

/* fun_00131100 0x131100, 112 bytes */
void scene_CharaSelectExit(int a)
{
    g_9bd9d0 = 0xFF;
    FUN_00155940();
    menu_charaSelectRelease();
    if (g_gameMode == 0xD) {
        FUN_00156380((int)s_3515d0);
    } else {
        FUN_00155dc0(a);
    }
}
