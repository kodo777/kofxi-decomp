#include "symbols.h"

/* scene 0x201 init (scene_TitleMenu, 192 bytes) */
extern void fx_initAll8(void);
extern void task_initPool(void);
extern void side_resetByMode(void);
extern void gfx_setFadeColors(int, int, int);
extern void result_resetState(void);
extern void result_createTask(int, int);
extern void result_clearFlag(void);
extern void FUN_0032d220(void);
extern void FUN_001a4b00(void);
extern void FUN_0032c7d0(void);
extern void scene_ReturnToTitle(int);
extern void FUN_0017b770(int);

void scene_TitleMenu(int p)
{
    task_initPool();
    fx_initAll8();
    FUN_0032d220();
    FUN_001a4b00();
    FUN_0032c7d0();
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
    scene_change(FUN_0017b770, p);
    g_9bb578 = 0;
}
