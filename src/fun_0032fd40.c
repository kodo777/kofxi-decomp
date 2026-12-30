#include "symbols.h"

extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);

/* menu_stepFadeIn 0x32FD40, 128 bytes */
/* desc: Lowers the fade level by 8, draws the fade quad and returns 1 when it reaches zero. */
int menu_stepFadeIn(void)
{
    g_1dde7e8 -= 8;
    if (g_1dde7e8 <= 0) {
        g_1dde7e8 = 0;
        return 1;
    }
    gfx_queueUiQuad(0, -16, -1, 640, 480, 0, 0, 16, 16, g_1dde7e8 & 0xff, 0, 0);
    return 0;
}
