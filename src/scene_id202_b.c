#include "symbols.h"
extern int  FUN_002fd280(void);

extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void pool_resetSlots9eb900(void);
extern void file_resetSceneResources(void);
extern void gfx_setFadeColors(int, int, int);
extern void save_startAutoSaveFlow(void);
extern void scene_ChallengeSelectEnter(void);
extern unsigned short g_9e9718;

/* scene_MainMenu_B 0x306EC0, 288 bytes */
void scene_MainMenu_B(void)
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
    setSceneId(0x202);
    menu_setCursorFromGameMode();
    sys_resetGameGlobals();
    gfx_setFadeColors(0, 0, 0);
    g_gameMode = GM_CHALLENGE;
    if (g_9e9718) {
        scene_setCurrent((int)scene_NewChallenger);
    } else if (FUN_002fd280()) {
        scene_setCurrentAndNext((int)save_startAutoSaveFlow, (SceneFn)scene_ChallengeSelectEnter);
    } else {
        scene_setCurrent((int)scene_ChallengeSelectEnter);
    }
}
