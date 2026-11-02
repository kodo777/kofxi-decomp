#include "symbols.h"

extern int           g_1dcf058;
extern unsigned char g_1dcf060;
extern char s_4043d0[];

extern void gfx_setBgColors(int, int, int);
extern void FUN_001a0d40(void);
extern void sys_resetForScene(void);
extern void FUN_001a0cc0(void);
extern void FUN_0019d740(int);
extern void FUN_00328eb0(int);
extern void FUN_00328f50(void);
extern void *task_create(void (*fn)(void), char *name, int a, int b, int c);

/* scene_GameOver 0x328E10, 160 bytes */
void scene_GameOver(int p)
{
    gfx_setBgColors(0, 0, 0);
    sys_resetForScene();
    FUN_001a0d40();
    setSceneId(0x306);
    task_create(FUN_00328f50, s_4043d0, 9, 0, 0);
    g_1dcf058 = 0;
    g_1dcf060 = 0;
    FUN_001a0cc0();
    scene_setNext(FUN_0019d740);
    scene_change(FUN_00328eb0, p);
}
