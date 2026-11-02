#include "symbols.h"

extern unsigned char g_4158c0;
extern int           g_415950;
extern int           g_415958;
extern short         g_415960;
extern char s_3dc4e0[];

extern void FUN_001a4b00(void);
extern void FUN_0032c7d0(void);
extern void side_flushPending(void);
extern void side_setReady(void);
extern void sys_resetForScene(void);
extern void gfx_setFadeColors(int, int, int);
extern void FUN_00130800(void);
extern void FUN_00131170(void);
extern void FUN_00130fa0(int);
extern void task_create(void (*fn)(void), char *name, int a, int b, int c);
extern void scene_LeaderSelect(int);

void scene_CharaSelect(int p)
{
    FUN_001a4b00();
    FUN_0032c7d0();
    side_flushPending();
    side_setReady();
    sys_resetForScene();
    gfx_setFadeColors(0, 0, 0);
    setSceneId(0x301);
    scene_setNext(scene_LeaderSelect);
    g_415958 = 0;
    g_415950 = 0;
    task_create(FUN_00131170, s_3dc4e0, 9, 4, 0);
    scene_change(FUN_00130fa0, p);
    g_4158c0 = 0;
    FUN_00130800();
    g_415960 = 0;
}
