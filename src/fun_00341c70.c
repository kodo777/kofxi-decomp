#include "symbols.h"

/* fun_00341c70 0x341C70, 80 bytes */
/* desc: Draws the viewer picture when the viewer is active and a couple of frames have passed. */
void scene_GalleryViewerDraw(void)
{
    if (g_1ddea60 != 0) {
        if (g_1ddea60 == 2 && g_1dde818 >= 2) {
            scene_GalleryViewerDrawPicture();
        }
    }
}
