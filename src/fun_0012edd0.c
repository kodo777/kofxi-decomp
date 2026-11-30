#include "symbols.h"

extern char g_411df0[];
extern void *FUN_0019f680(void *p, int v, int n);

/* gfx_loadCyclePalettes 0x12EDD0, 64 bytes */
/* desc: Fetches a resource and copies it into the palette rows at g_411df0 that gfx_cyclePalettes rotates. */
int gfx_loadCyclePalettes(void)
{
    g_411d10 = file_getPackEntry(5, 15);
    FUN_0019f680(g_411df0, g_411d10, 512);
    return 1;
}
