#include "symbols.h"

/* FUN_00341860 0x341860, 176 bytes */
void FUN_00341860(void)
{
    __int128 *p;

    p = (__int128 *)g_1ddea48;
    *p = 0;
    *(int *)p = g_1dde900 * 12 + 0x10000000;
    {
        int i;
        p = (__int128 *)g_1ddea48;
        i = g_1dde900;
        p[i * 12 + 1] = 0;
        ((int *)p)[i * 48 + 4] = 0x70000000;
    }
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, g_1ddea48);
    while (g_1000a000 & 0x100) {
    }
    scene_GalleryViewerResetPacket();
}
