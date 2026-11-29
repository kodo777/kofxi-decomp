#include "symbols.h"

extern signed char g_9ba218;
extern int g_9bb6a0;
extern signed char snd_stepBgmFadeOut(void);
extern void scene_gotoNext(int a);

/* FUN_0017be50 0x17BE50, 208 bytes */
void FUN_0017be50(int a)
{
    if (g_9ba218 != 0 && snd_stepBgmFadeOut() == 0) {
        if (g_9bb6a0 < 255) {
            g_9bb6a0 = g_9bb6a0 + 2;
        }
        gfx_drawWhiteFade(g_9bb6a0);
        return;
    }
    g_9bb6a0 = 0;
    g_9ba218 = 0;
    if (result_getClearState() == 0) {
        result_startClear();
    }
    if (result_getClearState() == 5) {
        scene_gotoNext(a);
    }
}
