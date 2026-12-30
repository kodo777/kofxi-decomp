#include "symbols.h"

/* scene_GalleryViewerFitPicture 0x3410B0, 192 bytes */
/* desc: Resets the gallery viewer's pan and sets the zoom so that the whole picture fits the screen. */
void scene_GalleryViewerFitPicture(void)
{
    float b, a;
    g_1ddea98 = 0;
    g_1ddea9c = 0;
    a = 640.0f / (float)g_1ddeaa8;
    b = 448.0f / (float)g_1ddeaac;
    g_1ddea94 = (a > b) ? b : a;
}
