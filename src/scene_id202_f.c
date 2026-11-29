#include "symbols.h"

extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void pool_resetSlots9eb900(void);
extern void file_resetSceneResources(void);
extern void save_startAutoSaveFlow(void);
extern void scene_ChallengeSelectEnter(void);
extern unsigned short g_9e9718;

/* scene_MainMenu_F 0x353FC0, 240 bytes */
void scene_MainMenu_F(void)
{
    task_initPool();
    slots_releaseAll();
    sys_resetGameGlobals();
    pool_resetSlots9eb900();
    file_resetSceneResources();
    side_deactivateAll();
    side_resetAll();
    side_clearStats();
    g_9bdae0 |= 2;
    g_9bda58[0] = 0;
    g_9bda58[1] = 0;
    sys_resetGameGlobals();
    pool_resetSlots9eb900();
    file_resetSceneResources();
    side_clearEntryState(0);
    side_clearEntryState(1);
    setSceneId(0x202);
    g_gameMode = GM_CHALLENGE;
    if (g_9e9718) {
        scene_setCurrent((int)scene_NewChallenger);
    } else {
        scene_setCurrentAndNext((int)save_startAutoSaveFlow, (SceneFn)scene_ChallengeSelectEnter);
    }
}
