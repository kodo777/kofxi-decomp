#include "symbols.h"

extern unsigned char g_9b4868;
extern int           g_9b4850;
extern char s_3dd4d0[];

extern void FUN_0031e7f0(int, int, int);
extern void FUN_001a0d40(void);
extern void FUN_001558c0(void);
extern void FUN_00155a10(void);
extern void FUN_0014d1f0(void);
extern void FUN_00197ff0(void);
extern void FUN_001a0cc0(void);
extern void FUN_0019d740(int);
extern void FUN_00170cb0(void);
extern void FUN_00170a90(int);
extern void task_create(void (*fn)(void), char *name, int a, int b, int c);

void scene_Continue(int p)
{
    FUN_0031e7f0(0, 0, 0);
    FUN_001a0d40();
    FUN_001558c0();
    FUN_00155a10();
    FUN_0014d1f0();
    FUN_00197ff0();
    setSceneId(0x304);
    scene_setNext(FUN_0019d740);
    FUN_001a0cc0();
    g_9b4868 = 0;
    g_9b4850 = 0;
    task_create(FUN_00170cb0, s_3dd4d0, 9, 0, 0);
    scene_change(FUN_00170a90, p);
}
