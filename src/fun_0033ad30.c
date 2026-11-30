#include "symbols.h"

extern signed char g_3d2db0[];
extern void stage_load(int a);

/* practice_changeStage 0x33AD30, 128 bytes */
void practice_changeStage(void)
{
    if (g_1dde871 != g_practice.o9 && g_practice.o9 != 0x11 && g_9e95c8 == 0) {
        task_initPool();
        stage_load(g_3d2db0[g_practice.o9]);
        snd_loadStageBankSync(g_stageId);
    }
}
