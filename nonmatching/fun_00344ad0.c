/* NON-MATCHING best attempt: best 94.8%: only diff is sw g_1de4300 hoisted before the sum loads instead of in bnez delay slot (g_1de42fc,g_1de4300 volatile; use '> 6' / '> 4' compares). Parked retry: only 4300 volatile puts the sw in the delay slot but drops the g_1de42fc reload at its compare (93.9%); local for g_1de42f8 (93.5%); sum into a local before the 4300 store (92.8%). Next idea: array view (&g_1de42f8)[1] for 42fc so the 42f8 store may alias it (non-volatile). */
#include "symbols.h"

extern int g_1dfbe80;
extern int g_1de42f8;
extern volatile int g_1de42fc;
extern volatile int g_1de4300;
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
    g_1de4300 = g_1dfbe80;
    if (g_1dfbe80 + (g_1de42f8 + g_1de42fc) == 0) {
        g_1dfbe90 = 0x24;
        FUN_00156350((int)FUN_00345690, (SceneFn)FUN_00344380);
        return;
    }
    if (g_1de42f8 > 6) {
        g_1de42f8 = 6;
    }
    if (g_1de42fc > 4) {
        g_1de42fc = 4;
    }
    if (g_1de4300 > 4) {
        g_1de4300 = 4;
    }
    FUN_001a8250(s_4050a0, 0, g_3d3f80, g_1de42f8);
    FUN_00156350((int)FUN_00345b20, (SceneFn)FUN_00344bd0);
}
