#include "symbols.h"

extern int           g_1dcf058;
extern unsigned char g_1dcf060;
extern char s_4043d0[];

extern void gfx_setFadeColors(int, int, int);
extern void side_flushPending(void);
extern void sys_resetForScene(void);
extern void side_setReady(void);
extern void FUN_0019d740(int);
extern void FUN_00328eb0(int);
extern void FUN_00328f50(void);
extern void *task_create(void (*fn)(void), char *name, int a, int b, int c);

/* scene_GameOver 0x328E10, 160 bytes */
void scene_GameOver(int p)
{
    gfx_setFadeColors(0, 0, 0);
    sys_resetForScene();
    side_flushPending();
    setSceneId(0x306);
    task_create(FUN_00328f50, s_4043d0, 9, 0, 0);
    g_1dcf058 = 0;
    g_1dcf060 = 0;
    side_setReady();
    scene_setNext(FUN_0019d740);
    scene_change(FUN_00328eb0, p);
}
