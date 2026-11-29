#include "symbols.h"

extern signed char g_9ba218;
extern int g_1dcf090;
extern char snd_stepBgmFadeOut(void);
extern void scene_gotoNext(int);
extern void scene_GalleryReturnFromDemo(void);

void FUN_00329560(int a)
{
    if (g_9ba218 != 0 && snd_stepBgmFadeOut() == 0) {
        if (g_1dcf090 < 255) {
            g_1dcf090 += 2;
        }
        gfx_drawWhiteFade(g_1dcf090);
        return;
    }
    g_1dcf090 = 0;
    g_9ba218 = 0;
    if (result_getClearState() == 0) {
        result_startClear();
    }
    if (result_getClearState() == 5) {
        if (g_gameMode == 10) {
            scene_change((SceneFn)scene_GalleryReturnFromDemo, a);
            slots_resetGlobals();
            side_deactivateAll();
        } else {
            scene_gotoNext(a);
        }
    }
}
