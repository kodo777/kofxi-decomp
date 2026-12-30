#include "symbols.h"
void gfx_loadTextureSlot(int a, void *b);

extern int g_1ddea6c;
extern unsigned char g_3d3f08[];
extern char D_0105E880[];
void stage_stopCameraAnim(void);
void menu_createItemTask(void *a, int b, signed char c, int d, int e, int f);
void scene_createGalleryItemTask(void *a, int b, int c, int d, int e, int f, int g, int h, int i, int j);
void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);

void scene_GalleryListItemTask(void);
void scene_GalleryMenu(void);
extern char s_404f08[];
#define F940 ((void *)scene_GalleryListItemTask)

#define SEQ(x) \
    scene_createGalleryItemTask(F940, 1, 1, 608, 112, 64, 0, 1, x, 0); \
    scene_createGalleryItemTask(F940, 0, 2, 32, 208, 576, 3, 4, 5, 0); \
    scene_createGalleryItemTask(F940, 1, 3, 608, 304, 64, 6, 7, 8, 1)

/* scene_GalleryDemoSelect 0x33F2C0, 1664 bytes */
/* desc: Gallery list screen with a loaded page preview image, used for the category that replays demo scenes. */
void scene_GalleryDemoSelect(void)
{
    switch (g_1dde818) {
    case 0:
        menu_createBackdropTask();
        gfx_loadTextureSlot(2, D_0105E880);
        gfx_loadTextureSlot(3, g_9ed840 + g_1ddea64 * 0x20400 + 0x691440);
        g_1dde808 = 0;
        g_1dde800 = 0;
        g_1dde7f8 = 0;
        stage_stopCameraAnim();
        g_1dde818 += 1;
        break;
    case 1:
        if (!(g_1dde7d0 & 3)) {
            switch (g_1dde7c8) {
            case 0:
                menu_createItemTask(F940, 1, g_1dde7c8, 640, 80, 320);
                g_1dde7c8 += 1;
                break;
            case 1:
                SEQ(2);
                g_1dde7c8 += 6;
                break;
            case 7:
                menu_createItemTask(F940, 0, 7, -288, 400, 64);
                g_1dde7c8 += 1;
                break;
            case 8:
                menu_createItemTask(F940, 1, 8, 640, 400, 480);
                g_1dde7c8 += 1;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2) && g_1dde7c8 >= 9) {
            task_create((void *)scene_GalleryCursorTask, s_404f08, 0, 0, 0);
            g_1dde810 = 0;
            g_1dde818 += 1;
        }
        g_1dde7d0 += 1;
        break;
    case 2:
        if (g_1dde7d0 < 0x55) {
            g_1dde7d0 += 1;
            if (g_1dde7d0 == 0x55)
                stage_stopCameraAnim();
        }
        break;
    case 3:
        if (g_1dde810 & 2) {
            g_1ddea64 += g_1ddea6c;
            if (g_1ddea64 < 0)
                g_1ddea64 = g_3d3f08[g_1ddea78] - 1;
            else if (g_1ddea64 >= g_3d3f08[g_1ddea78])
                g_1ddea64 = 0;
            gfx_loadTextureSlot(3, g_9ed840 + *(volatile int *)&g_1ddea64 * 0x20400 + 0x691440);
            g_1ddea68 = 0;
            g_1dde810 = 0;
            g_1dde7d0 = 0;
            g_1dde7c8 = 0;
            g_1dde818 = 4;
        }
        break;
    case 4:
        if (!(g_1dde7d0++ & 3)) {
            switch (g_1dde7c8) {
            case 1:
                SEQ(2);
                g_1dde7c8 += 7;
                break;
            case 0:
            case 7:
            case 8:
                g_1dde7c8 += 1;
                break;
            }
        }
        if (g_1dde810 & 2) {
            task_create((void *)scene_GalleryCursorTask, s_404f08, 0, 0, 0);
            g_1dde810 = 0;
            g_1dde818 = 2;
        }
        break;
    case 9:
        if ((g_1dde810 & 1) && (g_1dde810 & 2) && (g_1dde810 & 4)) {
            g_1ddea60 = 2;
            scene_setCurrent((int)scene_GalleryViewer);
            g_1dde818 = 0;
            gfx_queueUiQuad(0, -16, -1, 640, 480, 0, 0, 16, 16, (unsigned char)g_1dde7e8, 0, 0);
            g_1dde820 = 0x12;
        }
        break;
    case 10:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            scene_setCurrent((int)scene_GalleryMenu);
            g_1dde820 = 14;
            g_1dde818 = 0;
            g_1dde800 = 2;
            scene_GalleryInit();
        }
        break;
    }
}
