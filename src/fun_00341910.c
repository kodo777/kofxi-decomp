#include "symbols.h"
extern void scene_GalleryViewerDrawTile(int, int);
#include "divcheck.h"

extern char g_1dde9d0[];
extern void scene_GalleryViewerFlushPacket();
extern void FUN_001017f0(void *, void *);
extern void FUN_00101150(int, int);

/* scene_GalleryViewerDrawPicture 0x341910, 864 bytes */
/* desc: Draws the visible tiles of the zoomed and panned gallery picture. */
void scene_GalleryViewerDrawPicture(void)
{
    int s3;
    int j;
    int i = 0;
    int s0;
    int d;
    int t;
    float f;

    scene_GalleryViewerResetPacket();
    d = 128.0f * g_1ddea94;
    s3 = (int)(320.0f + (float)g_1ddeaa8 / 2.0f * g_1ddea94 - g_1ddea98) / d;
    if (s3 == 0)
        s3 = 1;
    if (!(g_1ddea9c < 0.0f)) {
        t = (int)(224.0f + (float)g_1ddeaac / 2.0f * g_1ddea94 - g_1ddea9c);
        if (t > 0)
            s0 = t / d;
        else
            s0 = 1;
        if (s0 == 0)
            s0 = 1;
    } else {
        t = (int)(g_1ddea9c + (224.0f + (float)g_1ddeaac / 2.0f * g_1ddea94)) / d;
        s0 = g_1ddeaa4;
        i = s0 - (t + 3);
        if (i < 0)
            i = 0;
    }
    s3++;
    s0++;
    if ((unsigned)g_1ddeaa0 < (unsigned)s3)
        s3 = g_1ddeaa0;
    if ((unsigned)g_1ddeaa4 < (unsigned)s0)
        s0 = g_1ddeaa4;
    for (; i < s0; i++) {
        for (j = 0; j < s3; j++) {
            FUN_001014c8(g_1dde9d0, (short)((g_1dde900 << 9) + 0x3480), 4, 0, 0, 0, 128, 128);
            FUN_0010cee0(0);
            FUN_001017f0(g_1dde9d0, (char *)g_1ddea58 + (((j + i * g_1ddeaa0) << 14) + 4) * 4);
            FUN_00101150(0, 0);
            scene_GalleryViewerDrawTile(j, i);
            g_1dde900 = g_1dde900 + 1;
            if (g_1dde900 == 2) {
                scene_GalleryViewerFlushPacket();
                g_1dde900 = 0;
            }
        }
    }
    scene_GalleryViewerFlushPacket();
}
