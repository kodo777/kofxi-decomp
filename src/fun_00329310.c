#include "symbols.h"

extern signed char g_9ba218;
extern int g_1dcf088;
extern signed char snd_stepBgmFadeOut(void);
extern void gfx_drawBlackFade(long a);
extern void scene_gotoNext(int a);
extern void scene_GalleryReturnFromDemo(int a);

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
        gfx_drawBlackFade(v);
        return;
    }
    g_1dcf088 = 0;
    g_9ba218 = 0;
    if (result_getClearState() == 0) {
        result_startClear();
    }
    if (result_getClearState() == 5) {
        if (g_gameMode == 10) {
            scene_change(scene_GalleryReturnFromDemo, arg);
            slots_resetGlobals();
            side_deactivateAll();
        } else {
            scene_gotoNext(arg);
        }
    }
}
