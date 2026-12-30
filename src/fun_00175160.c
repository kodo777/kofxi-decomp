/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define pad_getButtons FUN_00171cb0_shared_h
#define FUN_0019f6d0 FUN_0019f6d0_shared_h
#include "symbols.h"
#undef pad_getButtons
#undef FUN_0019f6d0

extern int FUN_0019f6d0(int a);
extern void side_setEntryGameOver(unsigned char idx);
extern unsigned short pad_getButtons(int a, int b);

/* hud_stepContinueCountdown 0x175160, 896 bytes */
/* desc: Draws a side's prompt label and two-digit seconds count, restarts the count at 20 on a coin event, lets button presses
 * shorten it, and puts the side in the game over state when it runs out. */
void hud_stepContinueCountdown(int a)
{
    int tens, ones;
    float x, y;
    unsigned short in;
    char *s;

    x = g_363760[a];
    gfx_drawString(s_366158, g_9bd538, x, -4.0f, 0, 1, 17.0f, 512.0f, -1, 0);
    if (g_9b9e58 == 1) {
        if (FUN_0019f6d0(a) == 1) {
            g_9bda80 = 20;
            g_9bda82 = 60;
        }
    } else if (g_9b9e58 == 2) {
        if (FUN_0019f6d0(a) == 1) {
            g_9bda80 = 20;
            g_9bda82 = 60;
        }
    }
    tens = g_9bda80 / 10;
    ones = g_9bda80 % 10;
    x = g_363770[a * 4];
    y = g_363770[a * 4 + 1];
    if (tens != 0) {
        s = g_3660c0[tens + 20];
        gfx_drawString(s, g_9bd538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    }
    x = g_363770[a * 4 + 2];
    y = g_363770[a * 4 + 3];
    s = g_3660c0[ones + 20];
    gfx_drawString(s, g_9bd538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    if (--g_9bda82 < 0) {
        g_9bda82 = 59;
        if (--g_9bda80 < 0) {
            g_9bda80 = 0;
            g_9bdaf0 &= ~(1 << a);
            g_9bdaf0 |= (1 << a) * 4;
            side_setEntryGameOver(a & 0xff);
            g_9bda78 = 0;
            g_9bda7a = 59;
        }
    }
    in = pad_getButtons(a, 2);
    if (g_9bda80 < 18 && (unsigned short)(in & 0x1f00)) {
        if (--g_9bda80 < 0) {
            g_9bda80 = 0;
            g_9bda82 = 0;
            g_9bdaf0 &= ~(1 << a);
            g_9bdaf0 |= (1 << a) * 4;
            side_setEntryGameOver(a & 0xff);
            g_9bda78 = 0;
            g_9bda7a = 59;
        } else {
            g_9bda82 = 59;
        }
    }
}
