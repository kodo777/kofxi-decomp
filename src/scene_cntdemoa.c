#pragma readonly_strings on   /* string literals in .rodata, as in the original build (docs/FILE-SPLITS.md) */
#include "symbols.h"
extern int           g_9b4850;
extern void gfx_setFadeColors(int, int, int);
extern void side_flushPending(void);
extern void sys_resetForScene(void);
extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void FUN_00197ff0(void);
extern void side_setReady(void);
extern void FUN_0019d740(int);
extern void FUN_00170cb0(void);
/* FUN_00170a90 0x170A90, 80 bytes */
extern char g_9b4868;
void side_setReady(void);
void FUN_00170ae0(int);
void FUN_00155940(void);
void FUN_00171160(void);
void FUN_00155dc0(int a);
extern unsigned char g_9bdb00;
extern unsigned char g_9b4830;
extern int           g_9b4828;
extern void FUN_00170c20(int);
extern void FUN_00170c70(int);
extern void FUN_001711b0(void);
typedef struct Task { int pad[4]; int *p; } Task;
extern Task *task_create(void (*fn)(void), char *name, int a, int b, int c);
void scene_Continue(int p);
void FUN_00170a90(int a);
void FUN_00170ae0(int a);
void scene_CntDemoB(int p);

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
    task_create(FUN_00170cb0, "cntDemoDirector", 9, 0, 0);
    scene_change(FUN_00170a90, p);
}
void FUN_00170a90(int a)
{
    if (g_9b4868 != 0) {
        side_setReady();
        scene_change(FUN_00170ae0, a);
    }
}
/* FUN_00170ae0 0x170AE0, 64 bytes */
void FUN_00170ae0(int a)
{
    g_9bd9d0 = 0xFF;
    FUN_00155940();
    FUN_00171160();
    FUN_00155dc0(a);
}
/* scene_CntDemoB 0x170B20, 256 bytes */
void scene_CntDemoB(int p)
{
    unsigned char v;
    int *q;

    sys_resetForScene();
    side_flushPending();
    task_initPool();
    slots_releaseAll();
    gfx_setFadeColors(0, 0, 0);
    setSceneId(0x305);
    scene_setNext(FUN_0019d740);
    g_9b4830 = 0;
    v = g_9bdb00;
    side_setReady();
    if ((g_settings.flags & SETF_3) && (v & 3) != 3) {
        q = task_create(FUN_001711b0, "cntDemoDirector", 9, 4, 0)->p;
        g_9b4828 = 0;
        *q = -1;
        scene_change(FUN_00170c20, p);
    } else {
        scene_change(FUN_00170c70, p);
    }
}
