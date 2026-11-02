#include "symbols.h"

extern unsigned char g_9bdb00;
extern unsigned char g_9b4830;
extern int           g_9b4828;
extern char s_3dd4d0[];

extern void gfx_setFadeColors(int, int, int);
extern void side_flushPending(void);
extern void sys_resetForScene(void);
extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void side_setReady(void);
extern void FUN_0019d740(int);
extern void FUN_00170c20(int);
extern void FUN_00170c70(int);
extern void FUN_001711b0(void);
typedef struct Task { int pad[4]; int *p; } Task;
extern Task *task_create(void (*fn)(void), char *name, int a, int b, int c);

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
        q = task_create(FUN_001711b0, s_3dd4d0, 9, 4, 0)->p;
        g_9b4828 = 0;
        *q = -1;
        scene_change(FUN_00170c20, p);
    } else {
        scene_change(FUN_00170c70, p);
    }
}
