#include "symbols.h"

extern signed char g_1dcf2a0;
extern short g_1dcf2a8;
extern char s_4044b8[];
extern void side_flushPending(void);
extern void sys_resetForScene(void);
extern void task_create(SceneFn, char *, int, int, int);
extern void FUN_00329960(int);
extern void FUN_003298d0(int);

/* FUN_00329840 0x329840, 144 bytes */
void FUN_00329840(int p)
{
    side_flushPending();
    sys_resetForScene();
    task_initPool();
    slots_releaseAll();
    g_1dcf2a8 = 0;
    g_1dcf2a0 = 0;
    task_create(FUN_00329960, s_4044b8, 9, 4, 0);
    scene_setNext(scene_CharaSelect);
    scene_change(FUN_003298d0, p);
}
