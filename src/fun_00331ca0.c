#include "symbols.h"
extern void menu_createItemTask(void (*fn)(), int a, signed char b, int c, int d, int e);
extern void menu_createLastItemTask(void (*fn)(), int a, signed char b, int c, int d, int e);
extern int menu_stepSelectionVertical(signed char a, int b);
extern int menu_stepSelectionHorizontal(signed char a, int b);
extern int pad_readButtons(int a, int b, int c);
extern void FUN_0014e3f0(int a, int b);
extern void scene_GameSettingsItemTask();
extern char s_404648[];
#define GO(m) (*(signed char *)&g_gameOpts.m)

/* scene_GameSettings 0x331CA0, 1344 bytes */
/* desc: Option sub-screen that creates the item and cursor tasks and edits the g_gameOpts values, with reset to defaults. */
void scene_GameSettings(void)
{
    short s;
    int a, n;

    switch (g_1dde818) {
    case 0:
        menu_createBackdropTask();
        g_1dde808 = g_1dde800;
        g_1dde818++;
        break;
    case 1:
        if (!(g_1dde7d0 & 1) && g_1dde7c8 < 11) {
            switch (g_1dde7c8) {
            case 0:
                menu_createItemTask(scene_GameSettingsItemTask, 1, 0, 640, 48, 352);
                g_1dde7c8++;
                break;
            case 1: case 2: case 3: case 4: case 5: case 6:
                menu_createItemTask(scene_GameSettingsItemTask, 0, g_1dde7c8, -512, (g_1dde7c8 - 1) * 32 + 80, 352);
                g_1dde7c8++;
                break;
            case 7:
                menu_createItemTask(scene_GameSettingsItemTask, 0, g_1dde7c8, -512, 288, 352);
                g_1dde7c8++;
                break;
            case 8:
                menu_createItemTask(scene_GameSettingsItemTask, 0, g_1dde7c8, -512, 336, 352);
                g_1dde7c8++;
                break;
            case 9:
                menu_createLastItemTask(scene_GameSettingsItemTask, 0, g_1dde7c8, -512, 400, 192);
                g_1dde7c8++;
                break;
            case 10:
                menu_createItemTask(scene_GameSettingsItemTask, 1, 10, 640, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818++;
            task_create(scene_GameSettingsCursorTask, s_404648, 0, 0, 0);
        }
        g_1dde7d0++;
        break;
    case 2:
        s = pad_readButtons(2, 0, 0);
        g_1dde808 = (signed char)menu_stepSelectionVertical(g_1dde808, 12);
        switch (g_1dde808) {
        case 0: GO(arcadeMode) = menu_stepSelectionHorizontal(GO(arcadeMode), 2); break;
        case 1: GO(o1) = menu_stepSelectionHorizontal(GO(o1), 8); break;
        case 2: GO(o2) = menu_stepSelectionHorizontal(GO(o2), 6); break;
        case 3: GO(o4) = menu_stepSelectionHorizontal(GO(o4), 3); break;
        case 4: GO(o3) = menu_stepSelectionHorizontal(GO(o3), 2); break;
        case 5: GO(o5) = menu_stepSelectionHorizontal(GO(o5), 8); break;
        case 6: GO(o6) = menu_stepSelectionHorizontal(GO(o6), 8); break;
        case 7: GO(o7) = menu_stepSelectionHorizontal(GO(o7), 2); break;
        case 8: GO(o8) = menu_stepSelectionHorizontal(GO(o8), 2); break;
        case 9: GO(o9) = menu_stepSelectionHorizontal(GO(o9), 2); break;
        case 10: GO(oA) = menu_stepSelectionHorizontal(GO(oA), 2); break;
        }
        if (s & 1) {
            gameOpts_reset();
            g_1dde7f8 = 0;
            FUN_0014e3f0(294, 0);
        } else if (((s & 0x2000) && g_1dde808 == 11) || (s & 0x4000)) {
            if (s & 0x2000) {
                FUN_0014e3f0(294, 0);
            } else {
                FUN_0014e3f0(318, 0);
            }
            g_1dde818++;
            g_1dde810 = 0;
        }
        break;
    case 3:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818 = g_1dde818 + 1;
        }
        break;
    case 4:
        scene_setCurrent((int)scene_OptionMenu);
        g_1dde820 = 1;
        g_1dde818 = 0;
        g_1dde800 = 0;
        g_1dde7f8 = 0;
        break;
    }
}
