/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_1ddea60 g_1ddea60_shared_h
#include "symbols.h"
#undef g_1ddea60

/* the gallery viewer's state at 0x1DDEA60, as far as this function reads it */
typedef struct {
    int w60, w64, w68, w6c, w70, w74, w78, w7c;
    int pad80[5];
    float zoom;                 /* 0x34 */
    float x;                    /* 0x38 */
    float y;                    /* 0x3C */
    unsigned int a;
    unsigned int b;
    unsigned int w;             /* 0x48 picture width */
    unsigned int h;             /* 0x4C picture height */
} View3414a0;

extern View3414a0 g_1ddea60;

/* FUN_003414a0 0x3414A0, 416 bytes */
/* desc: Builds the packet of picture tile (a, b): 128-pixel tiles scaled by the zoom, centred on 2048 and moved by the view
 * position; a tile left of x 0x400 gets size 0. */
void FUN_003414a0(unsigned int a, unsigned int b)
{
    int n, w, h;

    n = 128.0f * g_1ddea60.zoom;
    w = (int)(2048.0f - (float)(g_1ddea60.w / 2) * g_1ddea60.zoom);
    h = (int)(2048.0f - (float)(g_1ddea60.h / 2) * g_1ddea60.zoom);
    {
        int x = w, y = h;

        x += g_1ddea60.x + (unsigned int)(a * n);
        y += g_1ddea60.y + (unsigned int)(b * n);
        if (x + n < 0x400) {
            n = 0;
        }
        scene_GalleryViewerBuildTilePacket(x, y, n);
    }
}
