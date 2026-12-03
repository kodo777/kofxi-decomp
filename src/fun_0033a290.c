#include "symbols.h"
extern void save_startAutoSaveFlow(void);
extern unsigned char g_9cb288;

/* practice_quitToMainMenu 0x33A290, 256 bytes */
/* desc: Tears down the practice fight, resets sides and game globals and goes to the main menu. */
void practice_quitToMainMenu(void)
{
    practice_clearInputPlayFlags();
    task_initPool();
    pool_resetSlots9eb900();
    file_resetSceneResources();
    slots_releaseAll();
    slots_resetGlobals();
    side_resetAll();
    side_clearStats();
    g_9bdae0 |= 2;
    side_clearEntryState(0);
    side_clearEntryState(1);
    pause_close();
    g_9b6dc0 = 0;
    g_92f0f8 = 0;
    g_1d4d918 &= ~4;
    menu_setCursorFromGameMode();
    sys_resetGameGlobals();
    if (g_9cb288 != 0 && practice_optsChanged() != 0) {
        scene_setCurrentAndNext((int)save_startAutoSaveFlow, (SceneFn)scene_MainMenu_E);
        return;
    }
    scene_MainMenu_E();
}
