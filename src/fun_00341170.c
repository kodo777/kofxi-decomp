#include "symbols.h"

/* scene_GalleryViewerResetPacket 0x341170, 32 bytes */
/* desc: Resets the write pointer and buffer index of the gallery viewer's tile packet buffer. */
void scene_GalleryViewerResetPacket(void)
{
    g_1ddea38 = g_1ddea48 + 0x10;
    g_1dde900 = 0;
}
