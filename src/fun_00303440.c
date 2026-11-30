#include "symbols.h"

extern int g_1cb0c68;

/* gfx_flushUiQuads 0x303440, 64 bytes */
/* desc: Renders the queued UI quads once per frame and empties the queue. */
void gfx_flushUiQuads(void)
{
    if (g_gameMode == 10) {
        scene_GalleryViewerDraw();
    }
    gfx_renderUiQuads();
    g_1cb0c68 = 0;
}
