#include "symbols.h"

extern int  g_9bda38;
extern int  g_9bda48;
extern int  g_1d4d910;
extern char s_4035f8[];
extern void gfx_setFadeColors(int, int, int);

void scene_AttractDemoFight(int p)
{
    setSceneId(0x102);
    scene_setRankingPages(0, 0);
    scene_setNext(scene_AttractRanking);
    g_9bda38 = 1200;
    gfx_setFadeColors(0, 0, 0);
    g_1d4d910 = 0;
    g_9bda48 = 0;
    scene_setLabel(s_4035f8);
    scene_change(scene_GamePlayLoadWaitLoop, p);
}
