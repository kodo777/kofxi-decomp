#include "symbols.h"

extern int g_3d3fc0;
extern int g_1de42fc;
extern char s_4050a0[];
extern void FUN_001a8250(char *s, int n, int a, int b);
extern void FUN_00345b20(void);
extern void FUN_00344c20(void);

/* fun_00344bd0 0x344BD0, 80 bytes */
void FUN_00344bd0(void)
{
    FUN_001a8250(s_4050a0, 1, g_3d3fc0, g_1de42fc);
    FUN_00156350((int)FUN_00345b20, (SceneFn)FUN_00344c20);
}
