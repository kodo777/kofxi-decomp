#include "symbols.h"

/* FUN_0013e8b0 0x13E8B0, 240 bytes */
int FUN_0013e8b0(short *a, short *b, int c, int d)
{
    if (*a <= g_92f11c + c && *b <= g_92f11c + c && *b < *a) {
        return 2;
    }
    if (*a <= g_92f11c + d && *b <= g_92f11c + d && *a < *b) {
        return 1;
    }
    if (*a >= g_92f11e - c && *b >= g_92f11e - c && *a < *b) {
        return 2;
    }
    if (*a >= g_92f11e - d && *b >= g_92f11e - d && *b < *a) {
        return 1;
    }
    return 0;
}
