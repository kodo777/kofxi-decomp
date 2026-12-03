#include "symbols.h"

/* director_rewindToBankBase 0x322180, 48 bytes */
/* desc: Resets the director entry count to the second slot of the per-bank base table when that base exceeds the following one. */
void director_rewindToBankBase(void)
{
    if (g_1dcf030 < g_1dcf02c) {
        g_1dcf010 = g_1dcf02c;
    }
}
