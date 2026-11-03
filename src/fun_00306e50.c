#include "symbols.h"

void FUN_001a1c70(void);
void scene_MainMenu_C(void);
void FUN_001a0910(void);
void FUN_001a0430(void);
void FUN_00305940(void);
void FUN_003505c0(void);

/* fun_00306e50 0x306E50, 112 bytes */
void FUN_00306e50(void)
{
    task_initPool();
    slots_releaseAll();
    FUN_001a1c70();
    FUN_001a4b00();
    FUN_0032c7d0();
    scene_MainMenu_C();
    FUN_001a0910();
    FUN_001a0430();
    FUN_00305940();
    FUN_003505c0();
}
