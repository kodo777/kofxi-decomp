#include "symbols.h"
extern void FUN_001549b0(void);
extern int g_9be470;
extern unsigned char g_9e95b8;
extern char D_3441F0[];

/* sys_initGame 0x31F1F0, 272 bytes */
/* desc: Called by sys_main to reset the game subsystems and choose the first scene. */
void sys_initGame(void)
{
    result_initRankings();
    pad_resetButtonConfig();
    gfx_loadResidentImages();
    FUN_001549b0();
    FUN_00154700();
    result_resetState();
    side_resetDamageState();
    charRes_resetAll();
    if (g_9be470 != 0) {
        g_9bdae0 |= 2;
        scene_setCurrentAndNext((int)save_startArgBootLoadFlow, (SceneFn)D_3441F0);
    } else {
        g_9e9728 = 1;
        if (g_9e95b8 != 0) {
            scene_setCurrentAndNext((int)gfx_startProgressiveFlow, (SceneFn)FUN_002fff00);
        } else {
            scene_setCurrentAndNext((int)save_startBootLoadFlow, (SceneFn)func_003079C0);
        }
    }
    task_initPool();
    actor_resetCollisionQueue();
    actor_resetDrawQueue();
    fx_initAll8();
    sys_clearSceneWorkBuffers();
}
