#include "symbols.h"
extern int FUN_00128ef8(void);
#include "menuctx.h"
extern void menu_createItemTask(void (*fn)(), int a, signed char b, int c, int d, int e);
extern void menu_createLastItemTask(void (*fn)(), int a, signed char b, int c, int d, int e);
extern void scene_DisplaySettingsItemTask();
extern int menu_stepSelectionVertical(int, int);
extern int menu_stepSelectionHorizontal(int, int);
extern void FUN_0014e3f0(int, int);
extern int pad_readButtons(int, int, int);
extern void sys_setMemoryLayout(int);
extern char s_404648[];
#define S8(x) (*(signed char *)&(x))

/* scene_DisplaySettings 0x3342D0, 1264 bytes */
/* desc: Option sub-screen with two signed -24..23 adjustments and several toggles, shown over a randomly loaded preview. */
void scene_DisplaySettings(void)
{
    short s0;
    int t;
    int n;

    switch (g_1dde818) {
    case 0:
        menu_createBackdropTask();
        g_1dde808 = 0;
        g_1dde818++;
        sys_setMemoryLayout(1);
        menu_loadCsetData();
        g_menuCtx->f0 = FUN_00128ef8() % 32;
        g_menuCtx->f64 = 0;
        FUN_002041a0();
        FUN_00203ea0(g_menuCtx->f0);
        FUN_00205410();
        break;
    case 1:
        if (!(g_1dde7d0 & 3) && g_1dde7c8 < 11) {
            switch (g_1dde7c8) {
            case 0:
                menu_createItemTask(scene_DisplaySettingsItemTask, 1, 0, 640, 48, 360);
                g_1dde7c8++;
                break;
            case 1:
                menu_createItemTask(scene_DisplaySettingsItemTask, 1, 1, 640, 96, 344);
                g_1dde7c8++;
                break;
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                menu_createItemTask(scene_DisplaySettingsItemTask, 0, g_1dde7c8, -352, (g_1dde7c8 - 2) * 32 + 160, 200);
                g_1dde7c8++;
                break;
            case 9:
                menu_createLastItemTask(scene_DisplaySettingsItemTask, 0, 9, -352, 400, 200);
                g_1dde7c8++;
                break;
            case 10:
                menu_createItemTask(scene_DisplaySettingsItemTask, 1, 10, 640, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818++;
            g_1dde810 = 0;
            task_create(scene_DisplaySettingsCursorTask, s_404648, 0, 0, 0);
        }
        g_1dde7d0++;
        break;
    case 2:
        s0 = pad_readButtons(2, 0, 0);
        g_1dde808 = (signed char)menu_stepSelectionVertical((signed char)g_1dde808, 8);
        switch (g_1dde808) {
        case 0:
            S8(g_9cb280) = menu_stepSelectionHorizontal(S8(g_9cb280), 2);
            break;
        case 1:
            g_1dde7f8 = g_9cb283 + 24;
            t = scene_DisplaySettingsStepValue(g_1dde7f8, 48);
            g_1dde7f8 = t;
            g_9cb283 = t - 24;
            break;
        case 2:
            g_1dde7f8 = g_9cb284 + 24;
            t = scene_DisplaySettingsStepValue(g_1dde7f8, 48);
            g_1dde7f8 = t;
            g_9cb284 = t - 24;
            break;
        case 3:
            S8(g_9cb282) = menu_stepSelectionHorizontal(S8(g_9cb282), 2);
            break;
        case 4:
            S8(g_9cb281) = menu_stepSelectionHorizontal(S8(g_9cb281), 6);
            break;
        case 5:
            S8(g_9cb285) = menu_stepSelectionHorizontal(S8(g_9cb285), 2);
            break;
        case 6:
            S8(g_9cb286) = menu_stepSelectionHorizontal(S8(g_9cb286), 3);
            break;
        }
        if (s0 & 1) {
            opts_resetDisplay();
            FUN_0014e3f0(294, 0);
        }
        if (((s0 & 0x2000) && g_1dde808 == 7) || (s0 & 0x4000)) {
            if (s0 & 0x2000) {
                FUN_0014e3f0(294, 0);
            } else {
                FUN_0014e3f0(318, 0);
            }
            g_1dde818++;
        }
        break;
    case 3:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            scene_setCurrent((int)scene_OptionMenu);
            g_1dde820 = 1;
            g_1dde800 = 3;
            g_1dde7f8 = 0;
            g_1dde818 = 0;
        }
        break;
    }
}
