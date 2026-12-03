#include "symbols.h"
extern void task_initPool(void);
extern void side_resetByMode(void);
extern void gfx_setFadeColors(int, int, int);
extern void pool_resetSlots9eb900(void);
extern void file_resetSceneResources(void);

void scene_TitleMenu(int p)
{
    task_initPool();
    fx_initAll8();
    file_freeAllCachedCharaData();
    pool_resetSlots9eb900();
    file_resetSceneResources();
    gfx_setFadeColors(0, 0, 0);
    g_gameMode = GM_ARCADE;
    g_9bdad8 = 0;
    setSceneId(0x201);
    scene_setNext(scene_ReturnToTitle);
    side_resetByMode();
    g_9bb690 = 0;
    result_resetState();
    result_createTask(p, 9);
    result_clearFlag();
    scene_change(scene_TitleMenuLoop, p);
    g_9bb578 = 0;
}
