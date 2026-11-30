#include "symbols.h"

extern unsigned char g_9bda50;
extern int director_isCtrlDone(int a, int b);

/* hud_roundWinnerTask 0x192190, 832 bytes */
/* desc: Task that picks and plays the round result announcement for the winning side or a draw, then flags it finished and ends. */
void hud_roundWinnerTask(char *arg)
{
    unsigned char *p = *(unsigned char **)(arg + 0x10);

    switch (p[1]) {
    case 0:
        if ((unsigned)(g_gameMode - 7) < 2) {
            p[1] = 0x60;
            return;
        }
        switch (g_9bda50) {
        case 0:
            if (g_sides[0].b0a == 2 && g_gameMode != 13) {
                p[1] = 0x30;
            } else {
                p[1] = 0x11;
                if (g_settings.playStyle == 0) {
                    if (side_sumMemberHealth(0) == 0x150) {
                        p[1] = 0x10;
                    }
                } else if (g_sides[0].member[g_sides[0].b28].s08 == 0x70) {
                    p[1] = 0x10;
                }
            }
            break;
        case 1:
            if (g_sides[1].b0a == 2 && g_gameMode != 13) {
                p[1] = 0x30;
            } else {
                p[1] = 0x21;
                if (g_settings.playStyle == 0) {
                    if (side_sumMemberHealth(1) == 0x150) {
                        p[1] = 0x20;
                    }
                } else if (g_sides[1].member[g_sides[1].b28].s08 == 0x70) {
                    p[1] = 0x20;
                }
            }
            break;
        case 2:
        case 3:
        default:
            p[1] = 0x40;
            break;
        }
        g_1d4d918 |= 0x200;
        break;
    case 0x10:
        director_createCtrlTask(19, 1, 2);
        p[2] = 19;
        p[1] = 0x50;
        break;
    case 0x11:
        director_createCtrlTask(16, 1, 2);
        p[2] = 16;
        p[1] = 0x50;
        break;
    case 0x20:
        director_createCtrlTask(20, 1, 2);
        p[2] = 20;
        p[1] = 0x50;
        break;
    case 0x21:
        director_createCtrlTask(17, 1, 2);
        p[2] = 17;
        p[1] = 0x50;
        break;
    case 0x30:
        director_createCtrlTask(18, 1, 2);
        p[2] = 18;
        p[1] = 0x50;
        break;
    case 0x40:
        director_createCtrlTask(15, 1, 2);
        p[2] = 15;
        p[1] = 0x50;
        break;
    case 0x50:
        if (director_isCtrlDone(p[2], 2) != 0) {
            p[1] = 0x60;
        }
        break;
    case 0x60:
        g_1d4d918 |= 0x20;
        task_destroy(arg);
        break;
    }
}
