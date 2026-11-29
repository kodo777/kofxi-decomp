#include "symbols.h"

extern signed char g_9ba218;
extern int g_1dcf088;
extern signed char snd_stepBgmFadeOut(void);
extern void FUN_0017a400(long a);
extern void scene_gotoNext(int a);
extern void FUN_00342680(int a);

/* FUN_00329310 0x329310, 272 bytes */
void FUN_00329310(int arg)
{
    if (g_9ba218 != 0 && snd_stepBgmFadeOut() == 0) {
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
            scene_gotoNext(arg);
        }
    }
}
