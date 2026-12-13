#include "symbols.h"

extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);

/* menu_fadeOutTask 0x32FDC0, 176 bytes */
/* desc: Task that raises a full-screen fade to opaque and then sets a done flag. */
void menu_fadeOutTask(Task *task)
{
    int t;
    if (g_1dde818 == 0) {
        task_destroy(task);
        return;
    }
    t = g_1dde7e8 + 8;
    g_1dde7e8 = t;
    if (t > 255) {
        g_1dde7e8 = 255;
        task_destroy(task);
        g_1dde810 |= 4;
    }
    FUN_00302ea0(0, -16, -1, 640, 480, 0, 0, 16, 16, g_1dde7e8 & 0xff, 0, 0);
}
