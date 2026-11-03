#include "symbols.h"

extern char s_4050a0[];
extern char *g_3d3f80;
extern char *g_3d4040;
extern void FUN_001a82e0(char *s, int n, char *a, char *b);
extern void FUN_00345b20(void);
extern void FUN_00344d10(void);

/* fun_00344ca0 0x344CA0, 112 bytes */
void FUN_00344ca0(void)
{
    FUN_001a82e0(s_4050a0, 0, g_3d3f80 + g_1dfbe90 * 0x240 + 0x108, g_3d4040 + g_1dfbe90 * 0x1340);
    FUN_00156350((int)FUN_00345b20, (SceneFn)FUN_00344d10);
}
