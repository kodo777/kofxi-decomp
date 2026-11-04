#include "symbols.h"

/* FUN_0013e8b0 0x13E8B0, 240 bytes */
int FUN_0013e8b0(short *a, short *b, int c, int d)
{
    if (*a <= g_stage.marginLeft + c && *b <= g_stage.marginLeft + c && *b < *a) {
        return 2;
    }
    if (*a <= g_stage.marginLeft + d && *b <= g_stage.marginLeft + d && *a < *b) {
        return 1;
    }
    if (*a >= g_stage.marginRight - c && *b >= g_stage.marginRight - c && *a < *b) {
        return 2;
    }
    if (*a >= g_stage.marginRight - d && *b >= g_stage.marginRight - d && *b < *a) {
        return 1;
    }
    return 0;
}
