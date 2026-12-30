#include "symbols.h"
extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);

/* menu_closeBarsTask 0x32FE70, 256 bytes */
/* desc: Task that grows bars from the top and bottom of the screen and then sets a done flag. */
void menu_closeBarsTask(Task *task)
{
    if (g_1dde818 == 0) {
        task_destroy(task);
        return;
    }
    g_1dde7e8 += 2;
    if (g_1dde7e8 > 30) {
        g_1dde7e8 = 30;
        task_destroy(task);
        g_1dde810 |= 8;
    }
    gfx_queueUiQuad(0, -16, -1, 640, g_1dde7e8 * 8, 0, 0, 16, 16, 255, 0, 0);
    gfx_queueUiQuad(0, 464 - g_1dde7e8 * 8, -1, 640, g_1dde7e8 * 8, 0, 0, 16, 16, 255, 0, 0);
}
