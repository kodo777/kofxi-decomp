#include "symbols.h"
extern int FUN_00128ef8(void);
extern void stage_load(int a);

/* practice_pickRandomStage 0x33ADB0, 128 bytes */
void practice_pickRandomStage(void)
{
    int r;
    if (g_practice.o9 == 17) {
        do {
            r = FUN_00128ef8() % 17;
        } while (r == g_stageId);
        task_initPool();
        stage_load(r);
        snd_loadStageBankSync(g_stageId);
    }
}
