#include "symbols.h"
extern void task_initPool(void);
extern void side_resetByMode(void);
extern void gfx_setFadeColors(int, int, int);
extern void result_createTask(int, int);

void scene_Id200(int p)
{
    task_initPool();
    fx_initAll8();
    gfx_setFadeColors(0, 0, 0);
    setSceneId(0x200);
    scene_setNext(scene_ReturnToTitle);
    side_resetByMode();
    result_resetState();
    result_createTask(p, 8);
    result_clearFlag();
    scene_change(FUN_0017b580, p);
    g_9bb690 = 0;
    g_9bb578 = 0;
}
