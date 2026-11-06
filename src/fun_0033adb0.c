#include "symbols.h"

extern int FUN_00128ef8(void);
extern void FUN_001543f0(int a);
extern void FUN_0014b510(char a);

/* practice_pickRandomStage 0x33ADB0, 128 bytes */
void practice_pickRandomStage(void)
{
    int r;
    if (g_practice.o9 == 17) {
        do {
            r = FUN_00128ef8() % 17;
        } while (r == g_stageId);
        task_initPool();
        FUN_001543f0(r);
        FUN_0014b510(g_stageId);
    }
}
