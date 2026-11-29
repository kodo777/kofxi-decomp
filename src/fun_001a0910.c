#include "symbols.h"

extern unsigned char g_9bdb10;
extern unsigned char g_9bdaf8;
extern unsigned char g_9bdae8;
extern unsigned char g_9bdaa0;

/* side_deactivateAll 0x1A0910, 272 bytes */
/* desc: saves the active-side mask as the previous mask, clears the active and pending masks and marks every side inactive */
void side_deactivateAll(void)
{
    int i;
    if (g_9bdb10 != 0) {
        g_9bdb00 = g_9bdb10;
    }
    g_9bdb10 = 0;
    g_9bdaf8 = 0;
    g_9bdb08 = 0;
    g_9bdae8 = 0;
    for (i = 0; i < g_9bdaa0; i++) {
        g_sides[i].b0a = 0;
    }
}
