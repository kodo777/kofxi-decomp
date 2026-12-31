#include "symbols.h"
extern void gfx_initUiTextureSlots(int);
extern void menu_loadGraphics(int, int);
extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);
extern void gfx_drawUiPartSizedAlpha(char *, int, int, int, int, int);
extern void gfx_drawUiPart(char *, int, int);
extern char s_3d3c5c[];
extern char s_3d3c38[];
extern char s_3d3c44[];
extern char s_3d3c50[];
extern int g_3d3ee8[];

/* scene_GalleryViewer 0x340E10, 416 bytes */
/* desc: Full-screen gallery viewer scene that loads the selected picture, fades in and runs the viewer controls. */
void scene_GalleryViewer(void)
{
    if (g_1dde818 == 0) {
        g_1dde818++;
        menu_loadGraphics(0, 1);
        gfx_initUiTextureSlots(4);
        gfx_queueUiQuad(0, -16, -1, 640, 480, 0, 0, 16, 16, (unsigned char)g_1dde7e8, 0, 0);
    } else if (g_1dde818 == 1) {
        scene_GalleryViewerOpenPicture(g_1ddea68 + g_1ddea64 * g_3d3ee8[g_1ddea78]);
        g_1dde7e8 = 255;
        g_1dde818++;
        menu_stepFadeIn();
    } else {
        scene_GalleryViewerUpdate();
        if (g_1ddea74 != 0) {
            gfx_drawUiPartSizedAlpha(s_3d3c5c, 0, 380, 640, 64, 160);
            gfx_drawUiPart(s_3d3c38, 0, 380);
            gfx_drawUiPart(s_3d3c44, 192, 380);
            gfx_drawUiPart(s_3d3c50, 448, 380);
        }
        if (g_1dde818 == 2 && menu_stepFadeIn()) {
            g_1dde818 = 3;
        }
    }
}
