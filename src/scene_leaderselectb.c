#include "symbols.h"
extern void scene_WinQuoteDirectorTask(void);
extern unsigned char  g_9b4130;
extern unsigned char  g_9b4138;
extern unsigned char  g_9b4148;
extern unsigned short g_9b4140;
extern void task_initPool(void);
extern void slots_releaseAll(void);

void scene_WinQuote_A(int p)
{
    setSceneId(0x308);
    side_flushPending();
    sys_resetForScene();
    task_initPool();
    slots_releaseAll();
    g_9b4130 = 0;
    g_9b4138 = 0;
    g_9b4148 = 0;
    g_9b4140 = 0x96;
    task_create(scene_WinQuoteDirectorTask, "LeaderDirector", 9, 4, 0);
    scene_setNext(scene_dispatchNext);
    scene_change(scene_WinQuoteLoop, p);
}
void scene_WinQuote_B(int p)
{
    setSceneId(0x308);
    side_flushPending();
    sys_resetForScene();
    g_9b4130 = 0;
    g_9b4138 = 0;
    g_9b4148 = 1;
    g_9b4140 = 0x96;
    task_create(scene_WinQuoteDirectorTask, "LeaderDirector", 9, 4, 0);
    scene_setNext(scene_dispatchNext);
    scene_change(scene_WinQuoteLoop, p);
}
