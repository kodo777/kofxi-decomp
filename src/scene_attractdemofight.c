#include "symbols.h"

extern int  g_9bda38;
extern int  g_9bda48;
extern int  g_1d4d910;
extern char s_4035f8[];

extern void FUN_001307e0(int, int);
extern void gfx_setFadeColors(int, int, int);
extern void scene_setLabel(char *);
extern void scene_AttractRanking(int);
extern void FUN_0030d830(int);

void scene_AttractDemoFight(int p)
{
    setSceneId(0x102);
    FUN_001307e0(0, 0);
    scene_setNext(scene_AttractRanking);
    g_9bda38 = 1200;
    gfx_setFadeColors(0, 0, 0);
    g_1d4d910 = 0;
    g_9bda48 = 0;
    scene_setLabel(s_4035f8);
    scene_change(FUN_0030d830, p);
}
