#include "symbols.h"
extern void FUN_00154700(void);
extern void FUN_00156280(void *scene, int a, int b, int c, int d);
extern char scene_TitleMenu[];

/* sys_resetToTitle 0x31F300, 144 bytes */
/* desc: Resets the game subsystems on a soft reset and goes to the title menu. */
void sys_resetToTitle(void)
{
    FUN_001507a0();
    FUN_00303670();
    FUN_00154700();
    result_resetState();
    FUN_00175eb0();
    charRes_resetAll();
    FUN_00156280(scene_TitleMenu, 0, 0, 0, 0);
    task_initPool();
    FUN_00193d60();
    FUN_001738a0();
    fx_initAll8();
    FUN_00163c50();
}
