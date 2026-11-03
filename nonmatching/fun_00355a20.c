/* NON-MATCHING best attempt: best 76.3%: case 1 matches; case 0 (state byte==0) schedules differently: target loads g_1dfbee4 first, ori 0x1000 hoisted before stores, ori 0x40 separate, and switch emits 'beqz;nop' not beqzl. Tried switch, if/else order, |= split, local temp, folded ors. */
#include "symbols.h"

/* FUN_00355a20 0x355A20, 288 bytes */
int FUN_00355a20(void)
{
    unsigned int f;

    switch (g_1dfbed2) {
    case 0:
        g_1dfbee4 |= 0x1000;
        g_1dfbee8 = 8;
        g_1dfbf14 = 0x8F;
        g_1dfbee4 |= 0x40;
        g_1dfbed9 = 10;
        g_1dfbed2 += 1;
        break;
    case 1:
        f = g_1dfbedc;
        if (f & 0x10000) {
            g_1dfbedc = f & 0xFFFEFFFF;
            g_1dfbef4 += 1;
            if ((int)g_1dfbef4 >= 10) {
                g_1dfbf02 = 0x800;
                g_1dfbed2 = 0xFF;
                return 1;
            }
        }
        f = g_1d4d918;
        if ((f & 0x80) || (f & 0x40000)) {
            return 2;
        }
        break;
    }
    return 0;
}
