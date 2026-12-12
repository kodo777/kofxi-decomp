#include "symbols.h"

typedef struct { int a, b, c; } E12;
extern E12 g_3d2290[];
extern char s_404648[];
extern signed char g_9cb288;
extern void gfx_drawUiPart(void *, int, int);
extern void menu_createItemTask(void *, int, int, int, int, int);
extern void menu_createLastItemTask(void *, int, int, int, int, int);
extern short pad_readButtons(int, int, int);
extern int menu_stepSelectionVertical(int, int);
extern int menu_stepSelectionHorizontal(int, int);
extern void FUN_0014e3f0(int, int);
extern void scene_SaveDataMenuItemTask();

/* desc: Draws the small character icon for a character id in a ranking table entry. */
void scene_RecordsDrawCharaIcon(int a, int b, unsigned short i)
{
    gfx_drawUiPart(&g_3d2290[i + 17], a, b);
}

void FUN_00335d70(void)
{
    switch (g_1dde818) {
    case 100:
        menu_createBackdropTask();
        g_1dde818 = 1;
        break;
    case 0:
        menu_createBackdropTask();
        g_1dde808 = 0;
        g_1dde818++;
        break;
    case 1:
        if ((g_1dde7d0 & 3) == 0) {
            if (g_1dde7c8 < 6) {
                switch (g_1dde7c8) {
                case 0:
                    menu_createItemTask((void *)scene_SaveDataMenuItemTask, 1, (signed char)g_1dde7c8, 640, 64, 352);
                    g_1dde7c8++;
                    break;
                case 1:
                case 2:
                case 3:
                    menu_createItemTask((void *)scene_SaveDataMenuItemTask, 0, (signed char)g_1dde7c8, -512, 176 + (g_1dde7c8 - 1) * 32, 320);
                    g_1dde7c8++;
                    break;
                case 4:
                    menu_createLastItemTask((void *)scene_SaveDataMenuItemTask, 0, (signed char)g_1dde7c8, -512, 384, 192);
                    g_1dde7c8++;
                    break;
                case 5:
                    menu_createItemTask((void *)scene_SaveDataMenuItemTask, 1, 5, 640, 400, 480);
                    g_1dde7c8++;
                    break;
                }
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818++;
            g_1dde810 = 0;
            task_create((void *)scene_SaveDataMenuCursorTask, s_404648, 0, 0, 0);
        }
        g_1dde7d0++;
        break;
    case 2: {
        short pad = pad_readButtons(2, 0, 0);
        if ((g_1dde808 = (signed char)menu_stepSelectionVertical(*(signed char *)&g_1dde808, 4)) == 2) {
            g_9cb288 = menu_stepSelectionHorizontal(g_9cb288, 2);
        }
        if (pad & 0x2000) {
            switch (g_1dde808) {
            case 0:
                FUN_0014e3f0(294, 0);
                g_1dde818 = 4;
                break;
            case 1:
                FUN_0014e3f0(294, 0);
                g_1dde818 = 5;
                break;
            case 3:
                FUN_0014e3f0(294, 0);
                g_1dde818 = 3;
                break;
            }
        } else if (pad & 1) {
            g_9cb288 = 0;
            FUN_0014e3f0(294, 0);
        } else if (pad & 0x4000) {
            FUN_0014e3f0(318, 0);
            g_1dde818 = 3;
        }
        break;
    }
    case 3:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            scene_setCurrent((int)scene_OptionMenu);
            g_1dde820 = 1;
            g_1dde818 = 0;
            g_1dde800 = 6;
            g_1dde7f8 = 0;
        }
        break;
    case 4:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            scene_setCurrentAndNext((int)save_startWriteFlow, (SceneFn)FUN_00335d70);
            g_1dde818 = 100;
        }
        break;
    case 5:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            scene_setCurrentAndNext((int)save_startReadFlow, (SceneFn)FUN_00335d70);
            g_1dde818 = 100;
        }
        break;
    }
}
