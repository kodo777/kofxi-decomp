#include "symbols.h"

extern unsigned char  g_9b4130;
extern unsigned char  g_9b4138;
extern unsigned char  g_9b4148;
extern unsigned short g_9b4140;
extern char s_3dd350[];

extern void FUN_001a0d40(void);
extern void FUN_001558c0(void);
extern void FUN_0015dc30(void);
extern void FUN_0015dba0(int);
extern void FUN_0019d740(int);
extern void task_create(void (*fn)(void), char *name, int a, int b, int c);

void scene_LeaderSelectC(int p)
{
    setSceneId(0x308);
    FUN_001a0d40();
    FUN_001558c0();
    g_9b4130 = 0;
    g_9b4138 = 0;
    g_9b4148 = 1;
    g_9b4140 = 0x96;
    task_create(FUN_0015dc30, s_3dd350, 9, 4, 0);
    scene_setNext(FUN_0019d740);
    scene_change(FUN_0015dba0, p);
}
