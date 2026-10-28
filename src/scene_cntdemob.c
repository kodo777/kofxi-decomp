#include "symbols.h"

extern unsigned char g_92f364;
extern unsigned char g_9bdb00;
extern unsigned char g_9b4830;
extern int           g_9b4828;
extern char s_3dd4d0[];

extern void FUN_0031e7f0(int, int, int);
extern void FUN_001a0d40(void);
extern void FUN_001558c0(void);
extern void FUN_00155a10(void);
extern void FUN_0014d1f0(void);
extern void FUN_001a0cc0(void);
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

    FUN_001558c0();
    FUN_001a0d40();
    FUN_00155a10();
    FUN_0014d1f0();
    FUN_0031e7f0(0, 0, 0);
    setSceneId(0x305);
    scene_setNext(FUN_0019d740);
    g_9b4830 = 0;
    v = g_9bdb00;
    FUN_001a0cc0();
    if ((g_92f364 & 8) && (v & 3) != 3) {
        q = task_create(FUN_001711b0, s_3dd4d0, 9, 4, 0)->p;
        g_9b4828 = 0;
        *q = -1;
        scene_change(FUN_00170c20, p);
    } else {
        scene_change(FUN_00170c70, p);
    }
}
