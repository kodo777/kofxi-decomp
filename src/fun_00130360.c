#include "symbols.h"

extern void side_resetByMode(void);
extern int director_isCtrlDone(int a, int b);
extern unsigned char g_4155c0, g_4155c8;

/* desc: steps through ranking screens with white fades and sets the ranking done flag */
void scene_AttractRankingPagesLoop(void) {
    int a[11] = { 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23 };
    int b[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    switch (g_4155c0) {
    case 0:
        side_resetByMode();
        gfx_setFadeColors(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        director_resetSlots();
        director_createCtrlTask(24, 1, 0);
        g_4155c0 = 1;
        break;
    case 1:
        if (director_isCtrlDone(24, 0)) {
            director_killAllTasks();
            g_4155c0 = 2;
    case 2:
            director_createCtrlTask(a[(signed char)g_4155d8], 1, 0);
            g_4155c0 = 3;
        }
        break;
    case 3:
        if (director_isCtrlDone(a[(signed char)g_4155d8], 0)) {
            director_killAllTasks();
            g_4155c0 = 4;
    case 4:
            director_createCtrlTask(25, 1, 0);
            g_4155c0 = 5;
        }
        break;
    case 5:
        if (director_isCtrlDone(25, 0)) {
            director_killAllTasks();
            gfx_setFadeColors(0, 0, 0);
            g_4155c0 = 16;
    case 16:
            gfx_setFadeColors(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
            director_resetSlots();
            director_createCtrlTask(11, 1, 0);
            g_4155c0 = 17;
        }
        break;
    case 17:
        if (director_isCtrlDone(11, 0)) {
            director_killAllTasks();
            g_4155c0 = 18;
    case 18:
            director_createCtrlTask(b[(signed char)g_4155d0], 1, 0);
            g_4155c0 = 19;
        }
        break;
    case 19:
        if (director_isCtrlDone(b[(signed char)g_4155d0], 0)) {
            director_killAllTasks();
            g_4155c0 = 20;
    case 20:
            director_createCtrlTask(12, 1, 0);
            g_4155c0 = 21;
        }
        break;
    case 21:
        if (director_isCtrlDone(12, 0)) {
            gfx_setFadeColors(0, 0, 0);
            director_killAllTasks();
            g_4155c0 = 32;
    case 32:
            g_4155c8 = 1;
        }
        break;
    }
}
