#include "symbols.h"

/* fun_0033a6f0 0x33A6F0, 96 bytes */
extern void practice_pickRandomStage(void);
extern void FUN_0015c2f0(void);
extern void FUN_0014b030(void);
extern void FUN_0030da70(void);

void FUN_0033a6f0(void)
{
    practice_pickRandomStage();
    FUN_0015c2f0();
    FUN_00156380((int)FUN_0030da70);
    g_9e95c8 = 1;
    g_1dde8d8 = 0;
    g_1dde8d0 = 0;
    FUN_0014b030();
    FUN_0033ba10();
}
