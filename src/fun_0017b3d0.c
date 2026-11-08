#include "symbols.h"

extern signed char g_9ba218;
extern int g_9bb688;
extern signed char FUN_0014e350(void);
extern signed char FUN_00178460(void);
extern void FUN_0017a400(int a);
extern void FUN_0017a5d0(void);
extern void FUN_00155dc0(int a);
extern void FUN_001a0910(void);
extern void FUN_00342680(int a);

/* FUN_0017b3d0 0x17B3D0, 272 bytes */
void FUN_0017b3d0(int a)
{
    if (g_9ba218 != 0 && FUN_0014e350() == 0) {
        if (g_9bb688 < 255) {
            g_9bb688 = g_9bb688 + 2;
        }
        FUN_0017a400(g_9bb688);
        return;
    }
    g_9bb688 = 0;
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
