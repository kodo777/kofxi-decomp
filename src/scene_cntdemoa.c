#include "symbols.h"

extern unsigned char g_9b4868;
extern int           g_9b4850;
extern char s_3dd4d0[];

extern void gfx_setFadeColors(int, int, int);
extern void side_flushPending(void);
extern void sys_resetForScene(void);
extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void FUN_00197ff0(void);
extern void side_setReady(void);
extern void FUN_0019d740(int);
extern void FUN_00170cb0(void);
extern void FUN_00170a90(int);
extern void task_create(void (*fn)(void), char *name, int a, int b, int c);

void scene_Continue(int p)
{
    gfx_setFadeColors(0, 0, 0);
    side_flushPending();
    sys_resetForScene();
    task_initPool();
    slots_releaseAll();
    FUN_00197ff0();
    setSceneId(0x304);
    scene_setNext(FUN_0019d740);
    side_setReady();
    g_9b4868 = 0;
    g_9b4850 = 0;
    task_create(FUN_00170cb0, s_3dd4d0, 9, 0, 0);
    scene_change(FUN_00170a90, p);
}
