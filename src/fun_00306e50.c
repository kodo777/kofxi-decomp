#include "symbols.h"
void FUN_00305940(void);

/* fun_00306e50 0x306E50, 112 bytes */
void FUN_00306e50(void)
{
    task_initPool();
    slots_releaseAll();
    sys_resetGameGlobals();
    pool_resetSlots9eb900();
    FUN_0032c7d0();
    scene_MainMenu_C();
    side_deactivateAll();
    side_resetAll();
    FUN_00305940();
    FUN_003505c0();
}
