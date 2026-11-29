#include "symbols.h"
extern int  FUN_002fd280(void);

/* scene 0x202 init, variant A (scene_MainMenu_A, 256 bytes) */
extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void pool_resetSlots9eb900(void);
extern void file_resetSceneResources(void);
extern void pause_close(void);
extern void gfx_setFadeColors(int, int, int);
extern void save_startAutoSaveFlow(void);

void scene_MainMenu_A(void)
{
    task_initPool();
    slots_releaseAll();
    pool_resetSlots9eb900();
    file_resetSceneResources();
    side_deactivateAll();
    side_resetAll();
    side_clearStats();
    g_9bdae0 |= 2;
    g_9bda58[0] = 0;
    g_9bda58[1] = 0;
    pool_resetSlots9eb900();
    file_resetSceneResources();
    side_clearEntryState(0);
    side_clearEntryState(1);
    pause_close();
    menu_drawYesNo();
    side_deactivateAll();
    setSceneId(0x202);
    menu_setCursorFromGameMode();
    sys_resetGameGlobals();
    gfx_setFadeColors(0, 0, 0);
    if (FUN_002fd280()) {
        scene_setCurrentAndNext((int)save_startAutoSaveFlow, (SceneFn)scene_MainMenu_E);
    } else {
        scene_MainMenu_E();
    }
}
