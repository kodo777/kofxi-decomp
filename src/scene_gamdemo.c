#include "symbols.h"

extern int           g_1dcf058;
extern unsigned char g_1dcf060;
extern char s_4043d0[];

extern void gfx_setFadeColors(int, int, int);
extern void side_setReady(void);

/* scene_GameOver 0x328E10, 160 bytes */
void scene_GameOver(int p)
{
    gfx_setFadeColors(0, 0, 0);
    sys_resetForScene();
    side_flushPending();
    setSceneId(0x306);
    task_create(scene_GameOverDirectorTask, s_4043d0, 9, 0, 0);
    g_1dcf058 = 0;
    g_1dcf060 = 0;
    side_setReady();
    scene_setNext(scene_dispatchNext);
    scene_change(scene_GameOverLoop, p);
}
