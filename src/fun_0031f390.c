#include "symbols.h"
void scene_dispatch(void);
void FUN_001721e0(void);
void hud_updateEntryAndCredits(void);

/* desc: Runs one main-loop frame of game updates, the current scene and tasks, skipping most of them while paused. */
void sys_updateFrame(void) {
    if (g_9e9738 != 0) {
        pause_runPage();
    }
    if (g_9e9738 == 0) {
        FUN_001721e0();
        scene_dispatch();
    }
    if (g_9e9738 == 0) {
        hud_updateEntryAndCredits();
    }
    snd_updateFrame();
    gfx_clearPrimQueue();
    scene_runCurrent();
    task_runAll();
    if (g_9e9738 == 0) {
        gfx_drawPrimQueue();
        stage_drawObjectQueue();
        gfx_cyclePalettes();
        actor_flushDrawQueue();
    }
    if (g_9e9738 == 0) {
        pad_clearAllUnflaggedHoldTimes();
    }
}
