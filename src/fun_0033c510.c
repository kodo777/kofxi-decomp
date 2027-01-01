#include "symbols.h"
extern void menu_loadGraphics(int, int);
extern void menu_headerTask(void);
extern void practice_updateCommandRecord(int);
#include "practice.h"

extern int g_1dde8b8;
extern int g_1dde860;
extern int g_1dde864;
extern unsigned char g_9e9730;
extern unsigned char g_1dde880;
extern int g_3d2800[];
extern char s_404b90[];
extern unsigned short pad_readButtons(int, int, int);   /* its results are tested as short below: that is what the code does */
extern void FUN_0014e3f0(int, int);
extern signed char menu_moveCursorUpDown(int, int, int);
extern void pause_setPage(void *);

typedef struct {
    char pad0;
    char b1;
    short h2;
    short h4;
} T33c;

#define G_SEL (*(int *)&g_1dde8e8)
#define G_CUR (*(int *)&g_1dde8f0)

/* pause_practiceMenuPage 0x33C510, 1200 bytes */
/* desc: Top pause page of practice mode that selects resume, reset, command list, settings or a confirmed quit action. */
void pause_practiceMenuPage(void)
{
    switch (g_1dde818) {
    case 0:
        slots_releaseForPause();
        practice_pauseMenuStub();
        menu_loadGraphics(0, 7);
        menu_resetItemAnimState();
        pause_createOverlayTask();
        practice_clearInputPlayFlags();
        task_create(practice_menuOverlayTask, s_404b90, 0, 0, 0);
        G_CUR = 0;
        g_1dde818 = g_1dde818 + 1;
        break;
    case 1:
        if (!(short)pad_readButtons(g_9e9730, 1, 0x6000)) {
            G_CUR = menu_moveCursorUpDown((signed char)G_CUR, 9, (signed char)(g_9e9730 + 1));
        }
        if (menu_isButtonPressedNoDir(0x4000, (signed char)(g_9e9730 + 1))) {
            FUN_0014e3f0(0x13e, 0);
            g_1dde8b8 = 8;
            G_CUR = 8;
            G_SEL = 0;
            g_1dde818 = 2;
        } else if (menu_isButtonPressedNoDir(0x2000, (signed char)(g_9e9730 + 1))) {
            FUN_0014e3f0(0x126, 0);
            g_1dde8b8 = g_3d2800[G_CUR];
            switch (g_1dde8b8) {
            case 0:
                g_1dde8c8 = 0;
                practice_pauseMenuStub();
                practice_clearInputPlayFlags();
                g_1dde818 = 0;
                pause_close();
                break;
            case 1:
                g_1dde8c8 = 0;
                practice_pauseMenuStub();
                practice_clearInputPlayFlags();
                g_1dde818 = 0;
                pause_close();
                break;
            case 3:
                g_1dde860 = 1;
                g_1dde864 = 1;
                g_1dde818 = 3;
                break;
            case 2:
                pause_setPage(pause_openCommandList);
                g_1dde818 = 0;
                break;
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                g_1dde818 = 2;
                break;
            default:
                break;
            }
            G_SEL = 0;
        }
        break;
    case 2:
        if ((short)pad_readButtons(g_9e9730, 0, 0) & 0xa0) {
            FUN_0014e3f0(0x125, 0);
            G_SEL = !G_SEL;
        } else if (menu_isButtonPressedNoDir(0x2000, (signed char)(g_9e9730 + 1)) && g_1dde818 == 2) {
            FUN_0014e3f0(0x126, 0);
            if (G_SEL == 1) {
                int v = g_1dde8b8;
                switch (v) {
                case 4:
                case 5:
                case 6:
                    practice_updateCommandRecord(v);
                    g_1dde818 = 1;
                    break;
                case 7:
                    practice_updateCommandRecord(7);
                case 8: {
                    T33c *t;
                    g_9bd590 = 0;
                    practice_reopenSettingsMenu();
                    pause_setPage(pause_practiceSettingsPage);
                    g_9e95c0 = 9;
                    g_practice.o0 = g_1dde880;
                    menu_loadGraphics(0, 3);
                    menu_resetItemAnimState();
                    t = task_create(menu_headerTask, s_404b90, 0, 0x34, 0)->work;
                    t->h2 = 0;
                    t->h4 = -64;
                    t->b1 = 0;
                    g_9e95c0 = 0;
                    g_1dde818 = 1;
                    break;
                }
                }
            } else {
                g_1dde818 = 1;
            }
        } else if (menu_isButtonPressedNoDir(0x4000, (signed char)(g_9e9730 + 1))) {
            FUN_0014e3f0(0x13e, 0);
            g_1dde818 = 1;
        }
        break;
    case 3:
        practice_updateInputPalette();
        break;
    case 4:
        practice_updateInputComposer();
        break;
    case 9:
        break;
    }
}
