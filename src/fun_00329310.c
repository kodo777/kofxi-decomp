#include "symbols.h"

extern signed char g_9ba218;
extern int g_1dcf088;
extern signed char FUN_0014e350(void);
extern signed char FUN_00178460(void);
extern void FUN_0017a400(long a);
extern void FUN_0017a5d0(void);
extern void FUN_00155dc0(int a);
extern void FUN_00342680(int a);
extern void FUN_001a0910(void);

/* FUN_00329310 0x329310, 272 bytes */
void FUN_00329310(int arg)
{
    if (g_9ba218 != 0 && FUN_0014e350() == 0) {
        int v = g_1dcf088;
        if (v < 255) {
            int t = v + 2;
            g_1dcf088 = t;
            v = (int)(long)t;
        }
        FUN_0017a400(v);
        return;
    }
    g_1dcf088 = 0;
    g_9ba218 = 0;
    if (FUN_00178460() == 0) {
        FUN_0017a5d0();
    }
    if (FUN_00178460() == 5) {
        if (g_gameMode == 10) {
            scene_change(FUN_00342680, arg);
            slots_resetGlobals();
            FUN_001a0910();
        } else {
            FUN_00155dc0(arg);
        }
    }
}
