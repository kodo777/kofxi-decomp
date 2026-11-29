#include "symbols.h"
void FUN_00154ab0(void);
void FUN_001721e0(void);
void FUN_00174750(void);

void FUN_0031f390(void) {
    if (g_9e9738 != 0) {
        pause_runPage();
    }
    if (g_9e9738 == 0) {
        FUN_001721e0();
        FUN_00154ab0();
    }
    if (g_9e9738 == 0) {
        FUN_00174750();
    }
    FUN_0014c6e0();
    FUN_00303750();
    scene_runCurrent();
    task_runAll();
    if (g_9e9738 == 0) {
        FUN_00303830();
        FUN_001522e0();
        gfx_cyclePalettes();
        FUN_001739c0();
    }
    if (g_9e9738 == 0) {
        FUN_001726b0();
    }
}
