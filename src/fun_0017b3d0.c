#include "symbols.h"

extern signed char g_9ba218;
extern int g_9bb688;
extern signed char snd_stepBgmFadeOut(void);
extern void gfx_drawBlackFade(int a);
extern void scene_gotoNext(int a);
extern void scene_GalleryReturnFromDemo(int a);

/* FUN_0017b3d0 0x17B3D0, 272 bytes */
void FUN_0017b3d0(int a)
{
    if (g_9ba218 != 0 && snd_stepBgmFadeOut() == 0) {
        if (g_9bb688 < 255) {
            g_9bb688 = g_9bb688 + 2;
        }
        gfx_drawBlackFade(g_9bb688);
        return;
    }
    g_9bb688 = 0;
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
