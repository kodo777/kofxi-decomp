#include "symbols.h"
void FUN_00154ab0(void);
void FUN_001721e0(void);
void FUN_00174750(void);

/* desc: Runs one main-loop frame of game updates, the current scene and tasks, skipping most of them while paused. */
void sys_updateFrame(void) {
    if (g_9e9738 != 0) {
        pause_runPage();
    }
    if (g_9e9738 == 0) {
        FUN_001721e0();
        FUN_00154ab0();
    }
    if (g_9e9738 == 0) {
        FUN_00174750();
    }
    FUN_0014c6e0();
    gfx_clearPrimQueue();
    scene_runCurrent();
    task_runAll();
    if (g_9e9738 == 0) {
        gfx_drawPrimQueue();
        FUN_001522e0();
        gfx_cyclePalettes();
        actor_flushDrawQueue();
    }
    if (g_9e9738 == 0) {
        FUN_001726b0();
    }
}
