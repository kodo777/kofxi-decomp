/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_1ddea58 g_1ddea58_shared_h
#include "symbols.h"
#undef g_1ddea58

extern char *g_1ddea58;
extern char *g_1ddea50;
extern char D_0105E880[];
extern char g_1dde910[];
extern char g_1dde970[];

/* scene_GalleryViewerInit 0x340FB0, 208 bytes */
/* desc: Resets the gallery page, cursor and viewer flags, lays out the picture and packet buffers and prepares two image upload
 * descriptors. */
void scene_GalleryViewerInit(void)
{
    g_1ddea60 = 1;
    g_1ddea64 = 0;
    g_1ddea68 = 0;
    g_1ddea74 = 1;
    g_1ddea58 = D_0105E880;
    g_1ddea50 = g_1ddea58 + 0x500000;
    g_1ddea48 = g_1ddea50 + 0x100000;
    g_1ddea40 = g_1ddea48;
    scene_GalleryViewerResetPacket();
    scene_GalleryViewerResetPacket_2();
    FUN_001014c8(g_1dde970, 0x3480, 4, 0x13, 0, 0, 0x70, 0x50);
    FUN_001014c8(g_1dde910, 0x3E80, 1, 0, 0, 0, 16, 16);
}
