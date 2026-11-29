#include "symbols.h"

/* hud_stepEntryCountdown 0x1754E0, 256 bytes */
/* desc: draws a per-player string while a seconds countdown runs, then clears the player's bit */
void hud_stepEntryCountdown(int a)
{
    gfx_drawString(g_363790[a], -4.0f, 17.0f, 512.0f, s_366220, g_9bd538, 0, 1, -1, 0);
    if (--g_9bda7a < 0) {
        g_9bda7a = 59;
        if (--g_9bda78 < 0) {
            g_9bda78 = 0;
            g_9bdaf0 &= ~((1 << a) * 4);
            side_clearEntryState(a & 0xff);
        }
    }
}
