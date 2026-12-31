#include "symbols.h"
extern void scene_resetGameState(void);
extern void FUN_002fd0b0(void);
extern void FUN_002fd260(void);
extern void menu_loadGraphics(int, int);
extern void menu_resetRandomCharaPool(void);
extern void scene_GalleryMenu();
extern void s_352240();
extern unsigned char g_9e9740;
extern unsigned char g_1dfbf18;

/* scene_MainMenuStartMode 0x331460, 768 bytes */
/* desc: Releases menu resources and switches to the scene for the mode chosen on the main menu. */
void scene_MainMenuStartMode(signed char p)
{
    switch (g_1dde808) {
    case 0:
    case 2:
    case 4:
    case 6:
        gfx_initUiQuadBuffers();
        scene_resetGameState();
        side_join(p);
        g_9bdae0 |= 2;
        g_9e9718 = 0;
        stage_releaseResources();
        FUN_002fd260();
        menu_loadGraphics(0, 9);
        scene_setCurrent((int)scene_ModeSetup);
        break;
    case 1:
    case 3:
    case 5:
    case 8:
        gfx_initUiQuadBuffers();
        side_join(0);
        side_join(1);
        g_9bdae0 |= 2;
        g_9e9748 = p;
        g_practiceSaved.o0 = g_practice.o0;
        g_practiceSaved.o1 = g_practice.o1;
        g_practiceSaved.o2 = g_practice.o2;
        g_practiceSaved.o3 = g_practice.o3;
        g_practiceSaved.o4 = g_practice.o4;
        g_practiceSaved.o5 = g_practice.o5;
        g_practiceSaved.o6 = g_practice.o6;
        g_practiceSaved.o7 = g_practice.o7;
        g_practiceSaved.o8 = g_practice.o8;
        g_practiceSaved.o9 = g_practice.o9;
        g_practiceSaved.oA = g_practice.oA;
        g_1d11d40 = 0;
        g_9e9740 = 0;
        g_9e95c8 = 0;
        stage_releaseResources();
        FUN_002fd260();
        scene_setCurrent((int)scene_ModeSetup);
        if (g_1dde808 == 8) {
            menu_resetRandomCharaPool();
            menu_loadGraphics(0, 3);
        } else {
            menu_loadGraphics(0, 9);
        }
        break;
    case 7:
        g_1dde818 = 0;
        g_1dde800 = 0;
        g_1dde7f8 = 0;
        g_1dde820 = 19;
        challenge_resetState();
        g_1dfbf18 = 0;
        FUN_002fd260();
        menu_loadGraphics(0, 9);
        scene_setCurrent((int)s_352240);
        break;
    case 11:
        g_1dde818 = 0;
        g_1dde800 = 0;
        g_1dde7f8 = 0;
        g_1dde820 = 1;
        FUN_002fd0b0();
        scene_setCurrent((int)scene_OptionMenu);
        break;
    case 10:
        g_1dde818 = 0;
        g_1dde800 = 0;
        g_1dde7f8 = 0;
        g_1dde820 = 14;
        scene_setCurrent((int)scene_GalleryMenu);
        break;
    case 12:
        gfx_initUiQuadBuffers();
        g_9bdae0 |= 2;
        stage_releaseResources();
        FUN_002fd260();
        scene_setCurrent((int)net_bootMenuEnter);
        break;
    }
}
