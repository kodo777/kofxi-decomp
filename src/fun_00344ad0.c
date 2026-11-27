#include "symbols.h"

extern int g_1dfbe80;
extern int g_1de42f8[3];
extern int g_3d3f80;
extern char s_4050a0[];
extern void FUN_001a8250(char *s, int n, int a, int b);
extern void FUN_00345690(void);
extern void FUN_00344380(void);
extern void FUN_00345b20(void);
extern void FUN_00344bd0(void);

/* FUN_00344ad0 0x344AD0, 256 bytes */
void FUN_00344ad0(void)
{
    g_1de42f8[2] = g_1dfbe80;
    if (g_1dfbe80 + (g_1de42f8[0] + g_1de42f8[1]) == 0) {
        g_1dfbe90 = 0x24;
        FUN_00156350((int)FUN_00345690, (SceneFn)FUN_00344380);
        return;
    }
    if (g_1de42f8[0] > 6) {
        g_1de42f8[0] = 6;
    }
    if (g_1de42f8[1] > 4) {
        g_1de42f8[1] = 4;
    }
    if (g_1de42f8[2] > 4) {
        g_1de42f8[2] = 4;
    }
    FUN_001a8250(s_4050a0, 0, g_3d3f80, g_1de42f8[0]);
    FUN_00156350((int)FUN_00345b20, (SceneFn)FUN_00344bd0);
}
