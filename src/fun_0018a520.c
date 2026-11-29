#include "symbols.h"

/* side_countRemainingMembers 0x18A520, 272 bytes */
/* desc: Counts the side's team members that are not knocked out, or in the other play styles those with a non-negative member
 * value. */
int side_countRemainingMembers(unsigned char side)
{
    int n = 0;
    int i;
    if (g_settings.playStyle == 0) {
        for (i = 0; i < g_sides[side].b05; i++) {
            int *o = g_sides[side].memberPtr[i];
            if (o != 0 && !(*(unsigned char *)(o[4] + 0x4f0) & 0x80))
                n++;
        }
    } else {
        for (i = 0; i < g_sides[side].b05; i++) {
            if (g_sides[side].member[i].s08 >= 0)
                n++;
        }
    }
    return n;
}
