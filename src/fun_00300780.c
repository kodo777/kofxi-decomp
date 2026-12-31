#include "symbols.h"
extern void menu_drawMessageImage(int);

/* fun_00300780 0x300780, 112 bytes */
extern unsigned char g_1cb0c40;

/* desc: Called each frame by sys_main to draw the message images flagged in the pending bit mask and then clear it. */
void menu_drawQueuedMessageImages(void)
{
    int i;

    g_1c0a458 = g_1c0a490 + 0x10;
    for (i = 0; i < 3; i++) {
        if (g_1cb0c40 & (1 << i)) {
            menu_drawMessageImage(i);
        }
    }
    g_1cb0c40 = 0;
}
