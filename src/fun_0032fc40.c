#include "symbols.h"

/* scene 0x202 init, variant C (scene_MainMenu_E, 144 bytes) */
extern void FUN_001a0910(void);
extern void slots_resetGlobals(void);
extern void FUN_00301fd0(void);
extern void FUN_00301ae0(int, int);
extern void FUN_003303d0(void);

void scene_MainMenu_E(void)
{
    g_gameMode = GM_ARCADE;
    g_1dde820 = 0;
    g_1dde808 = 0;
    g_1dde818 = 0;
    g_1dde7e8 = 0;
    g_1dde7d8 = 8;
    FUN_001a0910();
    setSceneId(0x202);
    FUN_00156380((int)FUN_003303d0);
    slots_resetGlobals();
    FUN_00301fd0();
    FUN_00301ae0(0, 6);
    FUN_00301ae0(0, 9);
}
