#include "symbols.h"
extern void FUN_001a81e8(char *s, int n);

extern int g_1dfbe80;
extern int g_1de42fc;
extern char s_4050a0[];

/* fun_00344a80 0x344A80, 80 bytes */
void FUN_00344a80(void)
{
    g_1de42fc = g_1dfbe80;
    FUN_001a81e8(s_4050a0, 2);
    scene_setCurrentAndNext((int)FUN_00345b20, (SceneFn)FUN_00344ad0);
}
