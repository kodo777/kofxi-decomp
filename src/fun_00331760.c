#include "symbols.h"
extern int  FUN_002fd160(int a);
extern void menu_createItemTask(void (*fn)(), int a, signed char b, int c, int d, int e);
extern void menu_createLastItemTask(void (*fn)(), int a, signed char b, int c, int d, int e);
extern int menu_stepSelectionVertical(int, int);
extern void stage_stopCameraAnim(void);
extern void save_startAutoSaveFlow();
extern char scene_MainMenu[];
extern int g_3d1850[];
extern unsigned char g_3d1e78[];

/* scene_OptionMenu 0x331760, 896 bytes */
/* desc: Option menu that creates its entry tasks and switches to the chosen settings sub-screen or back to the main menu. */
void scene_OptionMenu(void)
{
    switch (g_1dde818) {
    case 0:
        menu_createBackdropTask();
        g_1dde808 = g_1dde800;
        g_1dde818 = g_1dde818 + 1;
        break;
    case 1:
        if (!(g_1dde7d0 & 3)) {
            if (g_1dde7c8 < 7) {
                menu_createItemTask(scene_OptionMenuItemTask, 0, g_1dde7c8, -288, g_1dde7c8 * 32 + 160, 32);
                g_1dde7c8 = g_1dde7c8 + 1;
            }
            if (g_1dde7c8 == 7) {
                menu_createLastItemTask(scene_OptionMenuItemTask, 1, g_1dde7c8, 640, 400, 480);
                g_1dde7c8 = g_1dde7c8 + 1;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818 = g_1dde818 + 1;
        }
        g_1dde7d0 = g_1dde7d0 + 1;
        break;
    case 2:
        g_1dde800 = (signed char)menu_stepSelectionVertical((signed char)g_1dde800, 8);
        g_1dde808 = g_1dde800;
        if (menu_checkButtonWithSound(0x2000, 3)) {
            g_9e9480 = ((g_9bea22 & 0x2000) != 0) ^ 1;
            g_1dde818 = 3;
            if (g_1dde808 == 7) {
                g_1dde818 = 4;
            }
            g_1dde810 = 0;
        } else if (menu_checkButtonWithSound(0x4000, 3)) {
            g_1dde818 = 4;
            g_1dde810 = 0;
        }
        if (g_1dde7d0 < 85) {
            g_1dde7d0 = g_1dde7d0 + 1;
            if (g_1dde7d0 == 85) {
                stage_stopCameraAnim();
            }
        }
        break;
    case 3:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            scene_setCurrent(g_3d1850[g_1dde808]);
            g_1dde820 = g_3d1e78[g_1dde808];
            g_1dde818 = 0;
            g_1dde800 = 0;
        }
        break;
    case 4:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            scene_setCurrent((int)scene_MainMenu);
            g_1dde820 = 0;
            g_1dde818 = 9;
            g_1dde800 = 5;
            g_1dde7f8 = 1;
            if (FUN_002fd160(5)) {
                scene_setCurrentAndNext((int)save_startAutoSaveFlow, (SceneFn)scene_MainMenu);
            } else {
                scene_setCurrent((unsigned int)scene_MainMenu);
            }
        }
        break;
    }
}
