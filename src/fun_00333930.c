#include "symbols.h"
extern void menu_createItemTask(void (*fn)(), int a, signed char b, int c, int d, int e);
extern void menu_createLastItemTask(void (*fn)(), int a, signed char b, int c, int d, int e);
extern int menu_stepSelectionVertical(int, int);
extern int menu_stepSelectionHorizontal(int, int);
extern void FUN_0014e3f0(int, int);
extern int pad_readButtons(int, int, int);
extern char s_404648[];

/* scene_SoundSettings 0x333930, 1072 bytes */
/* desc: Option sub-screen with a few settings and a track test that plays the chosen BGM number. */
void scene_SoundSettings(void)
{
    short pad;
    int n;
    int y;
    int st;

    st = g_1dde818;
    switch (st) {
    case 0:
        menu_createBackdropTask();
        g_1dde808 = g_1dde800;
        g_1dde818++;
        break;
    case 1:
        if (!(g_1dde7d0 & 3) && g_1dde7c8 < 8) {
            switch (g_1dde7c8) {
            case 0:
                menu_createItemTask(scene_SoundSettingsItemTask, 1, 0, 640, 64, 352);
                g_1dde7c8++;
                break;
            case 1: case 2: case 3: case 4: case 5:
                menu_createItemTask(scene_SoundSettingsItemTask, 0, g_1dde7c8, -512, (g_1dde7c8 - 1) * 32 + 144, 300);
                g_1dde7c8++;
                break;
            case 6:
                menu_createLastItemTask(scene_SoundSettingsItemTask, 0, 6, -512, 400, 192);
                g_1dde7c8++;
                break;
            case 7:
                menu_createItemTask(scene_SoundSettingsItemTask, 1, 7, 640, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818++;
            g_1dde810 = 0;
            task_create(scene_SoundSettingsCursorTask, s_404648, 0, 0, 0);
        }
        g_1dde7d0++;
        break;
    case 2:
        pad = (short)pad_readButtons(2, 0, 0);
        g_1dde808 = (signed char)menu_stepSelectionVertical(*(signed char *)&g_1dde808, 6);
        switch (g_1dde808) {
        case 0:
            g_9cb268 = menu_stepSelectionHorizontal(*(signed char *)&g_9cb268, 2);
            break;
        case 1:
            g_9cb269 = menu_stepSelectionHorizontal(*(signed char *)&g_9cb269, 2);
            break;
        case 2:
            g_9cb26a = menu_stepSelectionHorizontal(*(signed char *)&g_9cb26a, 8);
            break;
        case 3:
            scene_SoundSettingsStepOutput();
            break;
        case 4:
            g_1dde7f8 = (signed char)menu_stepSelectionHorizontal(*(signed char *)&g_1dde7f8, 0x2f);
            if (menu_isButtonPressed(0x2000, 3)) {
                snd_playBgmByListIndex(g_1dde7f8);
            }
            break;
        }
        if (pad & 1) {
            opts_resetSound();
            g_1dde7f8 = 0;
            FUN_0014e3f0(0x126, 0);
        } else if (((pad & 0x2000) && g_1dde808 == 5) || (pad & 0x4000)) {
            if (pad & 0x2000) {
                FUN_0014e3f0(0x126, 0);
            } else {
                FUN_0014e3f0(0x13e, 0);
            }
            slots_resetGlobals();
            g_1dde818++;
        }
        break;
    case 3:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            scene_setCurrent((int)scene_OptionMenu);
            g_1dde820 = 1;
            g_1dde800 = 2;
            g_1dde7f8 = 0;
            g_1dde818 = 0;
        }
        break;
    }
}
