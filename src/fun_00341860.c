#include "symbols.h"

typedef union { __int128 q; int w; char pad[192]; } S192;

/* scene_GalleryViewerFlushPacket 0x341860, 176 bytes */
/* desc: Terminates the gallery viewer's tile packet, sends it by DMA, waits for it to finish and resets the packet. */
void scene_GalleryViewerFlushPacket(void)
{
    *(__int128 *)g_1ddea48 = 0;
    *(int *)g_1ddea48 = g_1dde900 * 12 + 0x10000000;
    ((S192 *)(g_1ddea48 + 16))[g_1dde900].q = 0;
    ((S192 *)(g_1ddea48 + 16))[g_1dde900].w = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, g_1ddea48);
    while (g_1000a000 & 0x100) {
    }
    scene_GalleryViewerResetPacket();
}
