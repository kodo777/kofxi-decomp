#include "symbols.h"
#define G_SEL (*(int *)&g_1dde8e8)
extern int g_3d2830[];
extern int g_3d2834[];
extern unsigned short g_3d2640[];
extern unsigned short g_3d264c[];
extern void gfx_drawUiPart(unsigned short *, int, int);

/* desc: Draws the practice settings confirmation graphic or YES/NO text according to the current choice. */
void pause_drawPracticeConfirm(a, b, c)   /* K&R-style definition: its callers pass only a (b and c are scratch) */
    int a;
    int b;
    int c;
{
    switch (a) {
    case 0:
        b = g_3d2830[g_1dde8f0 * 2] + 0x120;
        c = g_3d2834[g_1dde8f0 * 2] - 0x18;
        goto tail;
    case 1:
        b = g_3d2830[g_1dde8f0 * 2] - 0x60;
        c = g_3d2834[g_1dde8f0 * 2] - 0x18;
        goto tail;
    case 2:
        if (G_SEL != 0) {
            menu_drawText(0xF8, 0xDC, s_404d68, 0);
            menu_drawText(0x10A, 0xDC, s_404d70, 1);
        } else {
            menu_drawText(0xF8, 0xDC, s_404d78, 1);
            menu_drawText(0x10A, 0xDC, s_404d80, 0);
        }
        return;
    default:
    tail:
        if (G_SEL != 0) {
            gfx_drawUiPart(g_3d2640, b, c);
        } else {
            gfx_drawUiPart(g_3d264c, b, c);
        }
    }
}
