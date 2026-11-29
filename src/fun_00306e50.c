#include "symbols.h"
void pause_close(void);

/* fun_00306e50 0x306E50, 112 bytes */
/* desc: Resets tasks, slots, globals and sides, goes to the main menu and closes the pause. */
void pause_quitToMainMenu(void)
{
    task_initPool();
    slots_releaseAll();
    sys_resetGameGlobals();
    pool_resetSlots9eb900();
    file_resetSceneResources();
    scene_MainMenu_C();
    side_deactivateAll();
    side_resetAll();
    pause_close();
    net_quitMatchFromPause();
}
