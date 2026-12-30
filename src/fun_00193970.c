#include "symbols.h"

extern signed char g_9bcf28;
extern char s_3de8f0[];

/* hud_createAttractDemoCtrl 0x193970, 12 bytes */
/* desc: Creates director control 79 when the attract demo fight starts. */
void hud_createAttractDemoCtrl(void)
{
    director_createCtrlTask(79, 1, 2);
}

/* FUN_00193980 0x193980 */
void FUN_00193980(int p)
{
    setSceneId(778);
    side_flushPending();
    sys_resetForScene();
    task_initPool();
    slots_releaseAll();
    gfx_setFadeColors(0, 0, 0);
    scene_setNext(scene_dispatchNext);
    g_9bcf20 = 0;
    g_9bcf28 = 0;
    task_create(scene_Id30ALoadTask, s_3de8f0, 9, 4, 0);
    scene_change(scene_Id30ALoop, p);
}
