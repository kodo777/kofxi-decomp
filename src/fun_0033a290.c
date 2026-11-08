#include "symbols.h"

extern void side_clearStats(void);
extern void FUN_001a0430(void);
extern void FUN_001a0b80(int);
extern void FUN_001a1c70(void);
extern void FUN_00306fe0(void);
extern void FUN_002ff690(void);
extern int practice_optsChanged(void);
extern void scene_MainMenu_E(void);
extern unsigned char g_9cb288;

/* FUN_0033a290 0x33A290, 256 bytes */
void FUN_0033a290(void)
{
    FUN_0033ba10();
    task_initPool();
    FUN_001a4b00();
    FUN_0032c7d0();
    slots_releaseAll();
    slots_resetGlobals();
    FUN_001a0430();
    side_clearStats();
    g_9bdae0 |= 2;
    FUN_001a0b80(0);
    FUN_001a0b80(1);
    FUN_00305940();
    g_9b6dc0 = 0;
    g_92f0f8 = 0;
    g_1d4d918 &= ~4;
    FUN_00306fe0();
    FUN_001a1c70();
    if (g_9cb288 != 0 && practice_optsChanged() != 0) {
        FUN_00156350((int)FUN_002ff690, (SceneFn)scene_MainMenu_E);
        return;
    }
    scene_MainMenu_E();
}
