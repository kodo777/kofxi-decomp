#include "symbols.h"

/* scene 0x200 init (scene_Id200, 160 bytes) */
extern void fx_initAll8(void);
extern void task_initPool(void);
extern void side_resetByMode(void);
extern void gfx_setFadeColors(int, int, int);
extern void result_resetState(void);
extern void result_createTask(int, int);
extern void result_clearFlag(void);
extern void scene_ReturnToTitle(int);
extern void FUN_0017b580(int);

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
