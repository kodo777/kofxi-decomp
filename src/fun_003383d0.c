#include "symbols.h"
#include "practice.h"

extern int pad_readButtons(int, int, int);
extern signed char menu_moveCursorUpDown(signed char, signed char, signed char);
extern void FUN_0014e3f0(int, int);
extern int *side_getPointActorByIndex(int);
extern unsigned short g_9bea26;
extern unsigned char *g_3d2e90[];
extern signed char g_3d2ec0[];
extern unsigned char *g_3d2ef0[];
extern signed char g_3d2f20[];
extern unsigned char *g_3d2f40[];
extern signed char g_3d2f78[];
extern int g_1dde8f0;
extern unsigned char g_1dde880;
extern unsigned char g_9e9730;

/* pause_practiceSettingsTask 0x3383D0, 1968 bytes */
/* desc: Input task of the practice settings page that moves the cursor and changes the g_practice values. */
void pause_practiceSettingsTask(int a)
{
    unsigned short pad;
    unsigned char s;
    unsigned char *p;
    unsigned char i;

    if (g_practice.o0 == 1) {
        pad = pad_readButtons(2, 2, 0);
        s = 3;
    } else {
        pad = pad_readButtons(g_9e9748, 2, 0);
        s = g_9e9748 + 1;
    }
    if (pad_readButtons(g_9e9748, 0, 8)) {
        task_destroy((void *)a);
        g_1dde818 = 3;
        return;
    }
    if (pad & 1) {
        practice_resetOpts();
        FUN_0014e3f0(0x126, 0);
    }
    if (g_1dde8f0 == 0) {
        if (!pad_readButtons(2, 1, 0x2000)) {
            g_1dde8f0 = menu_moveCursorUpDown(g_1dde8f0, 15, s);
        }
    } else {
        g_1dde8f0 = menu_moveCursorUpDown(g_1dde8f0, 15, s);
    }
    if ((pad & 0xa0) && !(pad & 0x50)) {
        switch (g_1dde8f0) {
        case 1:
            g_practice.o0 = menu_moveCursorLeftRight(g_practice.o0, 3, s);
            break;
        case 2:
            if (g_practice.o0 != 1 && g_practice.o0 != 2) {
                g_practice.o1 = menu_moveCursorLeftRight(g_practice.o1, 12, s);
            }
            break;
        case 3:
            if (g_practice.o0 != 1 && g_practice.o0 != 2 && g_practice.o1 != 11) {
                p = g_3d2e90[g_practice.o1];
                i = practice_findOptionIndex(p, g_practice.o2);
                i = menu_moveCursorLeftRight(i, g_3d2ec0[g_practice.o1], s);
                g_practice.o2 = p[i];
            }
            break;
        case 4:
            if (g_practice.o0 != 2 && !(g_practice.o0 == 0 && g_practice.o1 == 11)) {
                g_practice.o3 = menu_moveCursorLeftRight(g_practice.o3, 2, s);
            }
            break;
        case 5:
            if (g_practice.o0 != 1 && g_practice.o0 != 2 && g_practice.o1 != 7 && g_practice.o1 != 8
                && g_practice.o1 != 10 && g_practice.o1 != 11) {
                p = g_3d2f40[g_practice.o1];
                i = practice_findOptionIndex(p, g_practice.o4);
                i = menu_moveCursorLeftRight(i, g_3d2f78[g_practice.o1], s);
                g_practice.o4 = p[i];
            }
            break;
        case 6:
            g_practice.o5 = menu_moveCursorLeftRight(g_practice.o5, 2, s);
            break;
        case 7:
            g_practice.o6 = menu_moveCursorLeftRight(g_practice.o6, 4, s);
            break;
        case 8:
            if (g_practice.o5 == 1) {
                g_practice.o8 = menu_moveCursorLeftRight(g_practice.o8, 5, s);
            }
            break;
        case 9:
            g_practice.o9 = menu_moveCursorLeftRight(g_practice.o9, 18, s);
            break;
        case 10:
            if (g_practice.o0 != 2) {
                if (g_practice.o1 == 11 && g_practice.oA == 0) {
                    if (pad & 0x80) {
                        g_practice.oA = 2;
                    } else {
                        g_practice.oA = 1;
                    }
                } else {
                    p = g_3d2ef0[g_practice.o1];
                    i = practice_findOptionIndex(p, g_practice.oA);
                    i = menu_moveCursorLeftRight(i, g_3d2f20[g_practice.o1], s);
                    g_practice.oA = p[i];
                }
            }
            break;
        }
        practice_clampOpts();
    } else {
        if (menu_isButtonPressedNoDir(0x2000, g_9e9748 + 1) && g_1dde8f0 == 0) {
            if (g_1dde818 == 2) {
                FUN_0014e3f0(0x126, 0);
                task_destroy((void *)a);
                g_1dde818 = 3;
                return;
            }
        } else if (menu_isButtonPressed(0x2000, s) && g_1dde818 == 2) {
            switch (g_1dde8f0) {
            case 13:
                FUN_0014e3f0(0x126, 0);
                *(int *)&g_1dde8e8 = 0;
                scene_change((SceneFn)pause_practiceSettingsConfirmCharaSelect, a);
                break;
            case 14:
                FUN_0014e3f0(0x126, 0);
                *(int *)&g_1dde8e8 = 0;
                scene_change((SceneFn)pause_practiceSettingsConfirmMainMenu, a);
                break;
            case 12:
                FUN_0014e3f0(0x126, 0);
                g_1dde818 = 6;
                menu_resetItemAnimState();
                task_destroy((void *)a);
                break;
            case 11: {
                int *x = side_getPointActorByIndex(0);
                int *y = side_getPointActorByIndex(1);
                if (!(x[0x48c / 4] & 0x6000) && !(y[0x48c / 4] & 0x6000)
                    && !(x[0x494 / 4] & 0x10000) && !(y[0x494 / 4] & 0x10000)) {
                    FUN_0014e3f0(0x126, 0);
                    menu_resetItemAnimState();
                    g_1dde818 = 7;
                    g_1dde8f0 = 0;
                    g_9e95c0 = 9;
                    g_1dde880 = 0;
                    if (g_practice.o0 == 1) {
                        if (menu_isButtonPressed(0x2000, 1)) {
                            g_9e9730 = 0;
                        } else {
                            g_9e9730 = 1;
                        }
                        practice_applySideControl();
                        g_1dde880 = 1;
                    } else {
                        if (g_practice.o0 == 2) {
                            g_practice.o0 = 0;
                            practice_applySideControl();
                            g_1dde880 = 2;
                        }
                        g_9e9730 = g_9e9748;
                    }
                    task_destroy((void *)a);
                }
                break;
            }
            }
        }
    }
    practice_drawSettingsCursor();
}
