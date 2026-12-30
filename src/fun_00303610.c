#include "symbols.h"

/* gfx_bindCommonPalettes 0x303610, 48 bytes */
/* desc: Points the common palette table at entry 14 of pack 5 and returns the pointer. */
int gfx_bindCommonPalettes(char *msg)
{
    return g_411de0 = file_getPackEntry(5, 14);
}
