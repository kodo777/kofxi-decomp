#pragma divbyzerocheck on
#include "symbols.h"
#include "divcheck.h"

extern void gfx_drawUiPartSized(void *, int, int, int, int);
extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);
extern char s_3d2620[];

/* scene_RecordsDrawScore 0x335BF0, 336 bytes */
/* desc: Draws a ranking entry's number as up to eight digits without leading zeros. */
void scene_RecordsDrawScore(int x, int y, int value)
{
    int d;
    int i;
    int div;
    int started;
    int ty;

    gfx_drawUiPartSized(s_3d2620, x, y, 128, 16);
    ty = y - 14;
    started = 0;
    div = 10000000;
    for (i = 0; i < 8; i++) {
        d = value / div;
        value = value % div;
        div = div / 10;
        if (d != 0 || (d == 0 && started != 0)) {
            gfx_queueUiQuad(x, ty, -22477, 16, 16, (d % 16) * 16, (d / 16) * 16 + 336, 16, 16, 255, 0, 3);
            started = 1;
        }
        x += 16;
    }
}
