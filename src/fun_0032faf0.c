#include "symbols.h"
extern void menu_loadGraphics(int, int);

/* scene 0x202 init, variant A' (scene_MainMenu_C, 176 bytes) */
extern void slots_resetGlobals(void);
extern void FUN_0014e3f0(int, int);
extern void file_invalidateLoadCache(void);
extern void scene_MainMenu(void);

void scene_MainMenu_C(void)
{
    g_gameMode = GM_ARCADE;
    g_1dde820 = 0;
    g_1dde800 = 0;
    g_1dde7f8 = 0;
    g_1dde808 = 0;
    g_1dde818 = 0;
    g_1dde7e8 = 0;
    g_1dde7d8 = 8;
    setSceneId(0x202);
    scene_setCurrent((int)scene_MainMenu);
    slots_resetGlobals();
    FUN_0014e3f0(294, 0);
    file_invalidateLoadCache();
    menu_loadGraphics(0, 6);
    menu_loadGraphics(0, 9);
    snd_loadBank(1);
}
