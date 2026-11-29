#include "symbols.h"

/* scene_GalleryInit 0x341080, 48 bytes */
/* desc: Resets the gallery category, page, cursor and viewer flags. */
void scene_GalleryInit(void)
{
    g_1ddea60 = 1;
    g_1ddea64 = 0;
    g_1ddea68 = 0;
    g_1ddea7c = 0;
    g_1ddea74 = 1;
}
