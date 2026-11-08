/* NON-MATCHING best attempt: best 96.6%: v=g_1dcf090 int; after v=g+2 store target does extra dsll32/dsra32 sext into v0 then a0 (we only sext a0), and v lives in v0 not v1; tried long arg, long v, chained assign, if order */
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
        int v = g_1dcf090;
        if (v < 255) {
            v = g_1dcf090 = v + 2;
        }
        FUN_0017a3d0(v);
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
