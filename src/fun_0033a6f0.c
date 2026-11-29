#include "symbols.h"
extern void FUN_0015c2f0(void);
extern void FUN_0014b030(void);
extern void FUN_0030da70(void);

void FUN_0033a6f0(void)
{
    practice_pickRandomStage();
    FUN_0015c2f0();
    scene_setCurrent((int)FUN_0030da70);
    g_9e95c8 = 1;
    g_1dde8d8 = 0;
    g_1dde8d0 = 0;
    FUN_0014b030();
    FUN_0033ba10();
}
