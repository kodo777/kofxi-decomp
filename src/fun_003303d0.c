#include "symbols.h"
extern void scene_MainMenuDrawTask(void);
extern void menu_backgroundTask(void);

extern char g_mainMenuModes[];
extern char s_404648[];
extern void snd_playBgm(int id);
extern void stage_playCameraAnimOnce();
extern void stage_stopCameraAnim(int a, void *b);
extern void menu_createLastItemTask(void *a, int b, signed char c, int d, int e, int f);
extern void menu_createItemTask(void *a, int b, signed char c, int d, int e, int f);
extern int menu_stepSelectionVertical(signed char a, int b);
extern int menu_stepSelectionHorizontal(signed char a, int b);
extern void FUN_0014e3f0(int a, int b);
extern void pool_resetSlots9eb900(void);
extern void file_resetSceneResources(void);
extern void scene_MainMenuStartMode(signed char p);

/* desc: Main menu scene handler: builds the items, moves the cursor and starts the chosen mode or returns to title. */
void scene_MainMenu(void)
{
    int s0;
    int *p;

    switch (g_1dde818) {
    case 0:
        menu_createBackdropTask();
        g_1dde808 = (g_mainMenuModes + g_1dde7f8 * 6)[g_1dde800];
        g_1dde7c0 = 3;
        p =(int *)((int *)task_create(menu_backgroundTask, s_404648, 0, 0x34, 0))[4];
        s0 = g_1dde808;
        p[2] = s0;
        p[4] = 90;
        p[3] = 1;
        p[4] = 0;
        p[5] = 0;
        p[6] = 0;
        stage_stopCameraAnim(s0, p);
        g_1dde818 += 1;
        snd_playBgm(15);
        break;
    case 9:
        menu_createBackdropTask();
        g_1dde808 = (g_mainMenuModes + g_1dde7f8 * 6)[g_1dde800];
        g_1dde7c0 = 3;
        stage_playCameraAnimOnce(3);
        g_1dde818 = 1;
        snd_playBgm(15);
        break;
    case 1:
        if (!(g_1dde7d0 & 3) && g_1dde7c8 < 6) {
            if (g_1dde7c8 == 5)
                menu_createLastItemTask(scene_MainMenuDrawTask, 0, g_1dde7c8, -288, g_1dde7c8 * 32 + 192, 32);
            else
                menu_createItemTask(scene_MainMenuDrawTask, 0, g_1dde7c8, -288, g_1dde7c8 * 32 + 192, 32);
            g_1dde7c8 += 1;
        }
        if (!(g_1dde7d0 & 3)) {
            if (--g_1dde7c0 >= 0)
                menu_createItemTask(scene_MainMenuDrawTask, 1, g_1dde7c0 + 6, 640, g_1dde7c0 * 32 + 288, 352);
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2))
            g_1dde818 += 1;
        g_1dde7d0 += 1;
        break;
    case 2:
        g_1dde800 = (signed char)menu_stepSelectionVertical(g_1dde800, 6);
        g_1dde7f8 = (signed char)menu_stepSelectionHorizontal(g_1dde7f8, 2);
        g_1dde808 = (g_mainMenuModes + g_1dde7f8 * 6)[g_1dde800];
        if (g_1dde800 < 3 && pad_isAnyPortDisconnected()) {
            g_1dde7f8 = 0;
            g_1dde808 = g_mainMenuModes[g_1dde800];
        }
        s0 = 0;
        if (menu_isButtonPressed(0x2000, 1))
            s0 = 1;
        else if (menu_isButtonPressed(0x2000, 2))
            s0 = 2;
        else if (menu_isButtonPressed(0x4000, 3)) {
            g_1dde818 += 1;
            FUN_0014e3f0(318, 0);
            stage_releaseResources();
            sys_resetGameGlobals();
            pool_resetSlots9eb900();
            file_resetSceneResources();
            sys_resetToTitle();
            slots_resetGlobals();
            break;
        }
        if (s0) {
            if ((g_1dde808 == 1 || g_1dde808 == 3 || g_1dde808 == 5) && pad_isAnyPortDisconnected())
                break;
            FUN_0014e3f0(294, 0);
            slots_resetGlobals();
            g_9e9720 = s0 - 1;
            menu_resetItemAnimState();
            stage_playCameraAnimOnce();
            if (g_1dde808 != 11 && g_1dde808 != 7 && g_1dde808 != 10) {
                task_create(menu_closeBarsTask, s_404648, 0, 0, 0);
                g_1dde7e8 = 0;
                g_1dde818 = 4;
            } else {
                g_1dde818 = 5;
            }
        }
        break;
    case 4:
        if (g_1dde810 & 12) {
            g_gameMode = g_1dde808;
            scene_MainMenuStartMode(g_9e9720);
            g_1dde800 = 0;
            g_1dde7f8 = 0;
            g_1dde818 = 10;
        }
        break;
    case 5:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_gameMode = g_1dde808;
            scene_MainMenuStartMode(g_9e9720);
            g_1dde818 = 0;
        }
        break;
    }
}
