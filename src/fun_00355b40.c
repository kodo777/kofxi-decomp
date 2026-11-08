#include "symbols.h"

extern unsigned char g_1dfbed2;
extern unsigned char g_1dfbf15;
extern unsigned char g_1dfbf16;
extern int g_1dfbee4;
extern short g_9bda62;
extern short g_9bda64;
extern int FUN_003114d0(void);

/* FUN_00355b40 0x355B40, 256 bytes */
int FUN_00355b40(void)
{
    switch (g_1dfbed2) {
    case 0:
        g_1dfbf15 = 6;
        g_1dfbf16 = 5;
        g_1dfbed2 = g_1dfbed2 + 1;
        break;
    case 1:
        g_9bda60 = 99;
        g_9bda64 = 90;
        g_9bda62 = 90;
        g_1dfbed2 = g_1dfbed2 + 1;
        break;
    case 2:
        g_1dfbee4 |= 0x8000;
        if (g_1d4d918 & 0x40000) {
            if (g_9e9720 == FUN_003114d0()) {
                return 1;
            }
            return 2;
        }
        if (g_1d4d918 & 0x80) {
            return 2;
        }
        break;
    }
    return 0;
}
