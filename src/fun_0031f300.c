#include "symbols.h"
extern void FUN_00154700(void);
extern void scene_setInitial(void *scene, int a, int b, int c, int d);
extern char scene_TitleMenu[];

/* sys_resetToTitle 0x31F300, 144 bytes */
/* desc: Resets the game subsystems on a soft reset and goes to the title menu. */
void sys_resetToTitle(void)
{
    pad_resetButtonConfig();
    gfx_loadResidentImages();
    FUN_00154700();
    result_resetState();
    side_resetDamageState();
    charRes_resetAll();
    scene_setInitial(scene_TitleMenu, 0, 0, 0, 0);
    task_initPool();
    actor_resetCollisionQueue();
    actor_resetDrawQueue();
    fx_initAll8();
    sys_clearSceneWorkBuffers();
}
