/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_3d3830 g_3d3830_shared_h
#include "symbols.h"
#undef g_3d3830

/* a UI part: a rectangle of the UI texture (12 bytes) */
typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
    unsigned char z;
    unsigned char pad9[3];
} UiPart3404d0;

extern UiPart3404d0 g_3d3830[];
extern void gfx_drawUiPart(UiPart3404d0 *part, int x, int y);

/* scene_GalleryDrawPageIndicator 0x3404D0, 432 bytes */
/* desc: Draws a row of page marks for the gallery list with the current page highlighted. */
void scene_GalleryDrawPageIndicator(unsigned char a, unsigned char n, int x, unsigned int y)
{
    int i;

    if (g_1ddea78 == 2) {
        for (i = 0, y = y; i < n; i++) {
            if (i == a) {
                gfx_drawUiPart(&g_3d3830[g_3d3e98[i]], (x + (i * 32)) - 32, y);
            } else {
                gfx_drawUiPart(&g_3d3830[g_3d3ea0[i]], (x + (i * 32)) - 32, y);
            }
        }
    } else {
        for (i = 0, y = y; i < n; i++) {
            if (i == a) {
                gfx_drawUiPart(&g_3d3830[g_3d3e98[i]], x + (i * 32), y);
            } else {
                gfx_drawUiPart(&g_3d3830[g_3d3ea0[i]], x + (i * 32), y);
            }
        }
    }
}
