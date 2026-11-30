#include "symbols.h"

#define P64(o) (*(long *)(p + (o)))
#define W32(o) (*(int *)(g_1ddea38 + (o)))

/* scene_GalleryViewerResetPacket_2 0x341190, 32 bytes */
/* desc: identical body to scene_GalleryViewerResetPacket but on the second packet pointer and index globals. */
void scene_GalleryViewerResetPacket_2(void)
{
    g_1ddea30 = g_1ddea40 + 0x10;
    g_1dde8f8 = 0;
}

/* scene_GalleryViewerBuildTilePacket 0x3411b0, 740 bytes */
/* desc: Appends the GS packet for one square textured tile of the viewed picture. */
void scene_GalleryViewerBuildTilePacket(int a, int b, int c)
{
    char *p = g_1ddea38;

    P64(0) = 0x1000000000000004L;
    P64(8) = 14;
    P64(16) = 0;
    P64(24) = 63;
    P64(32) = (long)(g_1dde900 * 512 + 13440) | 0x2000000ddc010000L;
    P64(40) = 6;
    P64(48) = 96;
    P64(56) = 20;
    P64(64) = 5;
    P64(72) = 8;
    P64(80) = 0x60ab400000008001L;
    P64(88) = 0x413413L;
    g_1ddea38 += 0x60;
    W32(0) = 0;
    W32(4) = 0;
    W32(8) = 0;
    W32(12) = 0;
    g_1ddea38 += 0x10;
    W32(0) = 255;
    W32(4) = 128;
    W32(8) = 128;
    W32(12) = 128;
    g_1ddea38 += 0x10;
    W32(0) = a * 16;
    W32(4) = b * 16;
    W32(8) = 256;
    W32(12) = 0;
    g_1ddea38 += 0x10;
    W32(0) = 2048;
    W32(4) = 2048;
    W32(8) = 0;
    W32(12) = 0;
    g_1ddea38 += 0x10;
    W32(0) = 255;
    W32(4) = 128;
    W32(8) = 128;
    W32(12) = 128;
    g_1ddea38 += 0x10;
    W32(0) = (a + c) * 16;
    W32(4) = (b + c) * 16;
    W32(8) = 256;
    W32(12) = 0;
    g_1ddea38 += 0x10;
}
