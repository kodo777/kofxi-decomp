#include "symbols.h"
extern void menu_loadGraphics(int, int);

typedef struct { unsigned short a, b, c; char pad[6]; } PEnt;

extern int g_1dde7f0[];
extern int g_1dde7f4;
#define g_9bea20x ((PEnt *)&g_9bea20)
extern unsigned char g_9cb250[];
extern void scene_KeyConfigItemTask();   /* K&R-style, as its definition (0x332F20) */
extern void pause_returnToMenuPage(void);
extern void practice_initSettingsMenu(int arg);
extern void pause_setPage(void (*)(void));
extern void pause_createItemTask(void (*)(void), int, int, int, int, int);
extern signed char menu_moveCursorUpDown(signed char, signed char, signed char);
extern void FUN_0014e3f0(int, int);
extern void pad_resetKeyConfigState(void);
extern char s_404650[];

/* pause_keyConfigPage 0x333300, 1584 bytes */
/* desc: Pause-menu version of the two-player key config screen, reusing its item and cursor tasks. */
void pause_keyConfigPage(void)
{
    unsigned short i;
    unsigned short j;
    int c;
    int t;
    unsigned char *p;
    unsigned short pad;
    Task *r;

    switch (g_1dde818) {
    case 0:
        if (g_gameMode != 8) {
            menu_loadGraphics(0, 5);
        } else {
            menu_loadGraphics(0, 4);
        }
        g_1dde7f4 = 0;
        g_1dde7f0[0] = 0;
        menu_resetItemAnimState();
        g_1dde818++;
        break;
    case 1:
        if (!(g_1dde7d0 & 1) && g_1dde7c8 < 13) {
            i = 0;
            do {
                c = g_1dde7c8;
                switch (c) {
                case 1: case 2: case 3: case 4: case 5:
                case 6: case 7: case 8: case 9: case 10:
                    if (i == 0) {
                        pause_createItemTask(scene_KeyConfigItemTask, i, c, -192, (c - 1) * 32 + 80, 96);
                    } else {
                        pause_createItemTask(scene_KeyConfigItemTask, i, c, 640, (c - 1) * 32 + 80, 352);
                        g_1dde7c8++;
                    }
                    break;
                }
                i++;
            } while (i < 2);
            switch (g_1dde7c8) {
            case 0:
                pause_createItemTask(scene_KeyConfigItemTask, 1, 0, 640, 48, 352);
                g_1dde7c8++;
                break;
            case 11:
                pause_createLastItemTask(scene_KeyConfigItemTask, 0, 11, -512, 400, 192);
                g_1dde7c8++;
                break;
            case 12:
                pause_createItemTask(scene_KeyConfigItemTask, 1, 12, 640, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        if (g_1dde7d0 > 50) {
            i = 0;
            g_1dde818++;
            g_1dde810 = 0;
            do {
                r = task_create(scene_KeyConfigCursorTask, s_404650, 0, 52, 0);
                *(int *)((char *)r->work + 28) = i;
                i++;
            } while (i < 2);
        }
        g_1dde7d0++;
        break;
    case 2:
        i = 0;
        do {
            j = i;
            pad = g_9bea20x[j].b;
            g_1dde7f0[j] = menu_moveCursorUpDown(*(signed char *)&g_1dde7f0[j], 10, j + 1);
            if (pad & 1) {
                FUN_0014e3f0(294, 0);
                pad_setDefaultKeyConfig((unsigned char)i);
            } else if (g_1dde7f0[j] < 8) {
                p = g_9cb250 + j * 9;
                p[g_1dde7f0[j]] = menu_moveCursorLeftRight(p[g_1dde7f0[j]], 13, j + 1);
            } else if (g_1dde7f0[j] == 8) {
                if (pad & 0xa0) {
                    p = g_9cb250 + j * 9 + 8;
                    *p = menu_moveCursorLeftRight(*p, 2, j + 1);
                    if (*p) {
                        pad_startVibration((unsigned char)i, 20);
                    }
                } else if (pad & 0x2000) {
                    FUN_0014e3f0(293, 0);
                    p = g_9cb250 + j * 9;
                    p[8] ^= 1;
                    if (p[8]) {
                        pad_startVibration((unsigned char)i, 20);
                    }
                }
            }
            if ((menu_isButtonPressedNoDir(0x2000, j + 1) && g_1dde7f0[j] == 9) || menu_isButtonPressedNoDir(0x4000, j + 1)) {
                if (menu_isButtonPressedNoDir(0x2000, j + 1) && g_1dde7f0[j] == 9) {
                    FUN_0014e3f0(294, 0);
                } else {
                    FUN_0014e3f0(318, 0);
                }
                pad_resetKeyConfigState();
                menu_resetItemAnimState();
                g_1dde818 = 9;
            }
            i++;
        } while (i < 2);
        break;
    case 9:
        if (g_1dde7d0++ > 30) {
            menu_resetItemAnimState();
            g_1dde800 = 2;
            g_1dde7f8 = 0;
            g_1dde818 = 1;
            if (g_gameMode == 8) {
                practice_initSettingsMenu(1);
                pause_setPage(pause_practiceSettingsPage);
                menu_loadGraphics(0, 3);
                menu_resetItemAnimState();
                g_1dde810 |= 1;
                g_1dde818 = 1;
            } else {
                pause_setPage(pause_returnToMenuPage);
                g_1dde810 |= 1;
            }
        }
        break;
    }
}
