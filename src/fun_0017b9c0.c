#include "symbols.h"

extern signed char g_9ba218;
extern int g_9bb698;
extern signed char snd_stepBgmFadeOut(void);
extern void gfx_drawBlackFade(int a);

/* FUN_0017b9c0 0x17B9C0, 224 bytes */
void FUN_0017b9c0(int a)
{
    if (g_9ba218 != 0 && snd_stepBgmFadeOut() == 0) {
        if (g_9bb698 < 255) {
            g_9bb698 = g_9bb698 + 2;
        }
        gfx_drawBlackFade(g_9bb698);
        return;
    }
    g_9bb698 = 0;
    g_9ba218 = 0;
    if (result_getClearState() == 0) {
        result_startClear();
    }
    if (result_getClearState() == 5) {
        task_initPool();
        scene_change((SceneFn)scene_dispatchNext, a);
    }
}
