#include "symbols.h"

typedef struct { char pad[0x10]; char *data; } TaskRec;
extern TaskRec *task_create(void (*fn)(void), char *name, int a, int b, int c);
extern signed char g_9bcf28;
extern char s_3de8f0[];
extern void side_flushPending(void);
extern void sys_resetForScene(void);
extern void FUN_0019d740(int);
extern void FUN_00193ac0(void);
extern void FUN_00193a30(int);

/* FUN_00193970 0x193970, 12 bytes */
void FUN_00193970(void)
{
    FUN_00323890(79, 1, 2);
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
    scene_setNext(FUN_0019d740);
    g_9bcf20 = 0;
    g_9bcf28 = 0;
    task_create(FUN_00193ac0, s_3de8f0, 9, 4, 0);
    scene_change(FUN_00193a30, p);
}
