#include "symbols.h"

extern int g_1dfbe9c;
extern SceneFn g_1dfbea0;

/* FUN_00343700 0x343700, 64 bytes */
void FUN_00343700(int a, SceneFn b)
{
    g_1dfbe9c = a;
    g_1dfbea0 = b;
}

void FUN_00343720(void)
{
    scene_setCurrentAndNext(g_1dfbe9c, g_1dfbea0);
}
