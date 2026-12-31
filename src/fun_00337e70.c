#include "symbols.h"
extern void menu_loadGraphics(int, int);
extern void menu_headerTask(void);
extern void practice_updateCommandRecord(int);

typedef struct {
    char  a;
    char  b;
    short c;
    short d;
    char  pad6[6];
    int   e;
    char  pad10[4];
    int   g;
    int   h;
    int   i;
    char  pad20[12];
    int   j;
} TaskData;


extern char s_404b90[];
extern void pause_setPage(void *);
extern void practice_settingsItemTask(void);
extern void pause_createItemTask(void (*fn)(void), char v, char a, short b, int c, int d);

/* pause_practiceSettingsPage 0x337E70, 1376 bytes */
/* desc: Pause page that builds the practice settings rows and handles applying or leaving them. */
void pause_practiceSettingsPage(void)
{
    switch (g_1dde818) {
    case 0: {
        TaskData *t;
        slots_releaseForPause();
        menu_loadGraphics(0, 3);
        menu_resetItemAnimState();
        t = task_create(menu_headerTask, s_404b90, 0, 52, 0)->work;
        t->c = 0;
        t->d = -64;
        t->b = 0;
        pause_createOverlayTask();
        g_1dde818++;
        break;
    }
    case 1:
        if (!(g_1dde7d0 & 1) && g_1dde7c8 < 26) {
            switch (g_1dde7c8) {
            case 0:
                pause_createItemTask(practice_settingsItemTask, 1, 0, 640, 64, 416);
                g_1dde7c8++;
                break;
            case 1:
            case 3:
            case 5:
            case 7:
            case 9:
            case 11:
            case 13:
            case 15:
            case 17:
            case 19: {
                int y = (g_1dde7c8 - 1) / 2 * 24 + 96;
                pause_createItemTask(practice_settingsItemTask, 0, g_1dde7c8, -288, y, 64);
                g_1dde7c8++;
                pause_createItemTask(practice_settingsItemTask, 1, g_1dde7c8, 736, y, 512);
                g_1dde7c8++;
                break;
            }
            case 21:
            case 22:
            case 23:
                pause_createItemTask(practice_settingsItemTask, 0, g_1dde7c8, -288, (g_1dde7c8 - 21) * 24 + 336, 64);
                g_1dde7c8++;
                break;
            case 24:
                pause_createItemTask(practice_settingsItemTask, 1, 24, 640, 416, 416);
                g_1dde7c8++;
                break;
            case 25:
                pause_createLastItemTask(practice_settingsItemTask, 0, 25, -288, 304, 168);
                g_1dde7c8++;
                break;
            }
        }
        if (g_1dde7d0 > 43) {
            task_create(pause_practiceSettingsTask, s_404b90, 0, 0, 0);
            g_1dde810 = 0;
            g_1dde818++;
        }
        g_1dde7d0++;
        break;
    case 2:
        menu_resetItemAnimState();
        break;
    case 3:
        if (practice_needsFightReload()) {
            g_1dde7e8 = 0;
            task_create(menu_closeBarsTask, s_404b90, 0, 0, 0);
            g_1dde818 = 8;
            g_1dde810 = 0;
        } else if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde810 = 0;
            if (practice_applySettings())
                return;
        }
        break;
    case 4:
        if (g_1dde810 & 8) {
            practice_quitToModeSetup();
            g_1dde818 = 0;
        }
        break;
    case 5:
        if (g_1dde810 & 8) {
            practice_quitToMainMenu();
            g_1dde818 = 0;
        }
        break;
    case 6:
        if (g_1dde7d0++ > 30) {
            pause_setPage(pause_keyConfigPage);
            menu_resetItemAnimState();
            g_1dde818 = 0;
        }
        break;
    case 7:
        if (g_1dde7d0++ > 30) {
            task_create(practice_menuOverlayTask, s_404b90, 0, 0, 0);
            pause_setPage(pause_practiceMenuPage);
            menu_resetItemAnimState();
            practice_clearInputPlayFlags();
            menu_loadGraphics(0, 7);
            practice_updateCommandRecord(10);
            g_1dde818 = 1;
        }
        break;
    case 8:
        if (g_1dde810 & 8) {
            practice_applySettings();
        }
        break;
    case 9:
    case 10:
        break;
    }
}
