#include "symbols.h"

/* com_getCornerState 0x13E8B0, 240 bytes */
/* desc: Returns 1 or 2 when both fighters are near a stage edge, telling which of them is cornered, else 0. */
int com_getCornerState(short *a, short *b, int c, int d)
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
