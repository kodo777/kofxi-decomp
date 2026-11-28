#pragma readonly_strings on   /* string literals in .rodata, as in the original build (docs/FILE-SPLITS.md) */
#include "symbols.h"
extern unsigned char  g_9b4130;
extern unsigned char  g_9b4138;
extern unsigned char  g_9b4148;
extern unsigned short g_9b4140;
extern void side_flushPending(void);
extern void sys_resetForScene(void);
extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void FUN_0015dc30(void);
extern void FUN_0015dba0(int);
extern void FUN_0019d740(int);
extern void task_create(void (*fn)(void), char *name, int a, int b, int c);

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
    task_create(FUN_0015dc30, "LeaderDirector", 9, 4, 0);
    scene_setNext(FUN_0019d740);
    scene_change(FUN_0015dba0, p);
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
    task_create(FUN_0015dc30, "LeaderDirector", 9, 4, 0);
    scene_setNext(FUN_0019d740);
    scene_change(FUN_0015dba0, p);
}
