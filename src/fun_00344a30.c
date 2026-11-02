#include "symbols.h"

extern int g_1dfbe80;
extern int g_1de42f8;
extern char s_4050a0[];
extern void FUN_001a81e8(char *s, int n);
extern void FUN_00345b20(void);
extern void FUN_00344a80(void);

/* fun_00344a30 0x344A30, 80 bytes */
void FUN_00344a30(void)
{
    g_1de42f8 = g_1dfbe80;
    FUN_001a81e8(s_4050a0, 1);
    FUN_00156350((int)FUN_00345b20, (SceneFn)FUN_00344a80);
}
