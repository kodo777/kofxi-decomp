#include "symbols.h"


/* pause_getCommandListCharaId 0x307040, 96 bytes */
/* desc: Returns the command list index for a side's current character, offset by 0x30 when option 0 is 1. */
int pause_getCommandListCharaId(int side)
{
    int c =g_sides[side].member[g_sides[side].b03].m01;
    if (g_settings.arcadeMode == 1) {
        c += 0x30;
    }
    return c;
}
