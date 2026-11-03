/* NON-MATCHING best attempt: best 77.1%: switch on g_1dfbed2 + tail (a&0x80)||(a&0x40000) match; case 0 differs: target loads g_1dfbee4 first (lw a3) with unfilled delay slots (beqz+nop), ours schedules loads later. Tried flags local, RMW first, if/else (worse 66.9%), default placement */
#include "symbols.h"

/* FUN_00354d30 0x354D30, 240 bytes */
int FUN_00354d30(void)
{
    switch (g_1dfbed2) {
    case 0:
        g_1dfbee8 = 3;
        g_1dfbed9 = 5;
        g_1dfbef4 = 0;
        g_1dfbee4 = g_1dfbee4 | 0x40 | 0x80000;
        g_1dfbed2 += 1;
    default:
        break;
    case 1:
        if (g_1dfbedc & 1) {
            g_1dfbedc &= ~1;
            g_1dfbef4 = g_1dfbef4 + 1;
            if ((int)g_1dfbef4 >= 5) {
                return 1;
            }
        }
        break;
    }
    if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
        return 2;
    }
    return 0;
}
