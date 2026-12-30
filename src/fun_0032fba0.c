#include "symbols.h"
extern void menu_loadGraphics(int, int);
extern void slots_resetGlobals(void);
extern void file_invalidateLoadCache(void);
extern void scene_MainMenu(void);

void scene_MainMenu_D(void)
{
    g_gameMode = GM_ARCADE;
    g_1dde820 = 0;
    g_1dde800 = 3;
    g_1dde7f8 = 1;
    g_1dde808 = 7;
    g_1dde818 = 0;
    g_1dde7e8 = 0;
    g_1dde7d8 = 8;
    setSceneId(0x202);
    scene_setCurrent((int)scene_MainMenu);
    slots_resetGlobals();
    file_invalidateLoadCache();
    menu_loadGraphics(0, 6);
    menu_loadGraphics(0, 9);
}
