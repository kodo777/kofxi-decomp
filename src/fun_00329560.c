#include "symbols.h"

extern signed char g_9ba218;
extern int g_1dcf090;
extern char FUN_0014e350(void);
extern char FUN_00178460(void);
extern void FUN_0017a3d0(long);
extern void FUN_0017a5d0(void);
extern void FUN_001a0910(void);
extern void FUN_00155dc0(int);
extern void FUN_00342680(void);

void FUN_00329560(int a)
{
    if (g_9ba218 != 0 && FUN_0014e350() == 0) {
        if (g_1dcf090 < 255) {
            g_1dcf090 += 2;
        }
        FUN_0017a3d0(g_1dcf090);
        return;
    }
    g_1dcf090 = 0;
    g_9ba218 = 0;
    if (FUN_00178460() == 0) {
        FUN_0017a5d0();
    }
    if (FUN_00178460() == 5) {
        if (g_gameMode == 10) {
            scene_change((SceneFn)FUN_00342680, a);
            slots_resetGlobals();
            FUN_001a0910();
        } else {
            FUN_00155dc0(a);
        }
    }
}
