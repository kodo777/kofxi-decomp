#include "symbols.h"

extern int g_1dfbe80;
extern int g_1de42fc;
extern char s_4050a0[];
extern void FUN_001a81e8(char *s, int n);
extern void FUN_00345b20(void);
extern void FUN_00344ad0(void);

/* fun_00344a80 0x344A80, 80 bytes */
void FUN_00344a80(void)
{
    g_1de42fc = g_1dfbe80;
    FUN_001a81e8(s_4050a0, 2);
    FUN_00156350((int)FUN_00345b20, (SceneFn)FUN_00344ad0);
}
