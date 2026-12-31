/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define gfx_drawUiPartRotated FUN_00302bf0_shared_h
#define gfx_drawUiFullScreenImage FUN_00302d10_shared_h
#include "symbols.h"
#undef gfx_drawUiPartRotated
#undef gfx_drawUiFullScreenImage

extern unsigned char g_1dfbf18;
extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);
extern void gfx_drawUiFullScreenImage(int);
extern void gfx_drawUiPartRotated(void *, int, int, int, int);
extern char s_3d1890[];

/* menu_backgroundTask 0x331180, 736 bytes */
/* desc: Task that requests the stage backdrop and draws the dimming quad, full-screen image and rotating part behind the menu
 * screens. */
void menu_backgroundTask(int *arg0)
{
    int *p;
    int v;
    int s;

    s = g_1dde820;
    p = (int *)arg0[4];

    if (s == 0) {
        if (g_1dde818 == 10) {
            task_destroy(arg0);
            return;
        }
    }
    if (s == 19) {
        if (g_1dde818 == 10) {
            task_destroy(arg0);
            return;
        }
    }
    if (s == 18) {
        task_destroy(arg0);
        return;
    }
    stage_requestDraw();
    switch (g_1dde820) {
    case 2: case 3: case 4: case 5:
    case 8: case 9: case 10: case 11: case 12: case 13:
        gfx_queueUiQuad(0, 0, -22497, 640, 448, 0, 0, 32, 32, 112, 0, 0);
        break;
    case 19:
        if (g_1dfbf18 == 0)
            gfx_queueUiQuad(0, 0, -22497, 640, 448, 0, 0, 32, 32, 112, 0, 0);
        break;
    }
    if (g_1dde820 != 19)
        gfx_drawUiFullScreenImage(19);
    else if (g_1dfbf18 == 0)
        gfx_drawUiFullScreenImage(19);
    if (g_1dde820 == 0 || g_1dde820 == 1 || g_1dde820 == 14) {
        if (p[2] != g_1dde808) {
            p[5] = 5;
            p[2] = g_1dde808;
        }
        if (p[5] >= 0) {
            if (p[4] >= 166)
                p[3] = -p[3];
            if (p[4] < 16)
                p[3] = 1;
            p[4] = p[4] + p[3];
            p[5] = p[5] - 1;
        }
        v = p[4];
        if (v >= 90)
            v -= 90;
        else
            v += 270;
        gfx_drawUiPartRotated(s_3d1890, 432, 16, -22457, v);
    }
}
