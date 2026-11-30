#include "symbols.h"
extern void gfx_drawUiPart(char *, int, int);
extern unsigned short D_3D3834[][6];

static inline void drawC(char *p, int k, int x, int y)
{
    x -= (unsigned)D_3D3834[k][0] >> 1;
    gfx_drawUiPart(p + k * 12, x, y);
}

/* scene_GalleryDrawThumbSlot 0x340680, 496 bytes */
/* desc: Draws one gallery list slot, showing the locked placeholder when the entry is not unlocked. */
void scene_GalleryDrawThumbSlot(int a, int b, int i)
{
    char *p = g_3d3830;

    if (g_1ddea78 == 0) {
        if (i + g_1ddea64 * 18 < 40) {
            if (scene_GalleryIsPageSlotUnlocked(i)) {
                gfx_drawUiPart(p + (i + (g_1ddea64 * 18 + 46)) * 12, a, b);
            } else {
                gfx_drawUiPart(p + 144, a, b);
            }
        }
    } else if (g_1ddea78 == 1) {
        if (i + g_1ddea64 * 18 < 36) {
            gfx_drawUiPart(p + (i + (g_1ddea64 * 18 + 46)) * 12, a, b);
        }
    } else if (i + g_1ddea64 * 9 < 34) {
        int o, k;
        if (scene_GalleryIsPageSlotUnlocked(i)) {
            gfx_drawUiPart(p + (i + 92) * 12, a, b);
        } else {
            gfx_drawUiPart(p + 1092, a, b);
        }
        drawC(p, i + (g_1ddea64 * 9 + 102), a + 64, b + 56);
    }
}
