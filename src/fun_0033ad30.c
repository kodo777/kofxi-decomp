#include "symbols.h"

extern signed char g_3d2db0[];
extern void FUN_001543f0(int a);
extern void FUN_0014b510(char a);

/* practice_changeStage 0x33AD30, 128 bytes */
void practice_changeStage(void)
{
    if (g_1dde871 != g_practice.o9 && g_practice.o9 != 0x11 && g_9e95c8 == 0) {
        task_initPool();
        FUN_001543f0(g_3d2db0[g_practice.o9]);
        FUN_0014b510(g_stageId);
    }
}
