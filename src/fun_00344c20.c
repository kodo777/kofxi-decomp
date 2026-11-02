#include "symbols.h"

extern int g_3d4000;
extern int g_1de4300;
extern char s_4050a0[];
extern void FUN_001a8250(char *s, int n, int a, int b);
extern void FUN_00345b20(void);
extern void FUN_00344c70(void);

/* fun_00344c20 0x344C20, 80 bytes */
void FUN_00344c20(void)
{
    FUN_001a8250(s_4050a0, 2, g_3d4000, g_1de4300);
    FUN_00156350((int)FUN_00345b20, (SceneFn)FUN_00344c70);
}
