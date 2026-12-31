#include "symbols.h"
extern void gfx_queueUiQuadRotated(int, int, int, int, int, int, int, int, int, int, int, int, int);

static inline int center(int c, int s)
{
    return c - s / 2;
}

/* pause_challengeDetailTask 0x3530F0, 432 bytes */
/* desc: task created from the challenge pause menu that zooms in the current challenge's detail panel */
void pause_challengeDetailTask(Task *task)
{
    int h, w, y, x;
    if (g_1dde818 != 1 || g_9e9738 == 0) {
        task_destroy(task);
        return;
    }
    if (g_1dfbf28 >= 0.05f) {
        g_1dfbf28 = g_1dfbf28 - 0.05f;
    } else {
        g_1dde810 = 2;
        g_1dfbf28 = 0;
    }
    w = 192.0f * (1.0f - g_1dfbf28);
    h = 512.0f * (1.0f - g_1dfbf28);
    y = center(240, h) - 16;
    x = center(320, w);
    gfx_queueUiQuadRotated(x, y, -22477, w, h, 32, 0, 192, 512, 208, 0, 0, 90);
    gfx_queueUiQuadRotated(x, y, -22477, w, h, 32, 0, 192, 512, 255, 0, 1, 90);
}
