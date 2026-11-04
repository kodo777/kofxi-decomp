#include "symbols.h"

/* scene 0x202 init, variant A (scene_MainMenu_A, 256 bytes) */
extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void FUN_001a4b00(void);
extern void FUN_0032c7d0(void);
extern void FUN_001a0910(void);
extern void FUN_001a0430(void);
extern void side_clearStats(void);
extern void FUN_001a0b80(int);
extern void FUN_00305940(void);
extern void FUN_00339fd0(void);
extern void FUN_00306fe0(void);
extern void FUN_001a1c70(void);
extern void gfx_setFadeColors(int, int, int);
extern int  FUN_002fd280(void);
extern void FUN_002ff690(void);
extern void scene_MainMenu_E();

void scene_MainMenu_A(void)
{
    task_initPool();
    slots_releaseAll();
    FUN_001a4b00();
    FUN_0032c7d0();
    FUN_001a0910();
    FUN_001a0430();
    side_clearStats();
    g_9bdae0 |= 2;
    g_9bda58[0] = 0;
    g_9bda58[1] = 0;
    FUN_001a4b00();
    FUN_0032c7d0();
    FUN_001a0b80(0);
    FUN_001a0b80(1);
    FUN_00305940();
    FUN_00339fd0();
    FUN_001a0910();
    setSceneId(0x202);
    FUN_00306fe0();
    FUN_001a1c70();
    gfx_setFadeColors(0, 0, 0);
    if (FUN_002fd280()) {
        FUN_00156350((int)FUN_002ff690, (SceneFn)scene_MainMenu_E);
    } else {
        scene_MainMenu_E();
    }
}
