#include "symbols.h"

extern int  g_9bda38;
extern int  g_9bda48;
extern int  g_1d4d910;
extern char s_403608[];

extern void gfx_setFadeColors(int, int, int);

void scene_GamePlay(int p)
{
    setSceneId(0x303);
    scene_setNext(scene_dispatchAfterBattle);
    g_9bda38 = 0;
    g_1d4d910 = 0;
    g_9bda48 = 0;
    gfx_setFadeColors(0, 0, 0);
    scene_setLabel(s_403608);
    scene_change(scene_GamePlayLoadWaitLoop, p);
}
