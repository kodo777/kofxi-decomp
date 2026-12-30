#include "symbols.h"

extern char s_404f08[];
extern int g_1ddea6c;
extern unsigned char g_3d3f08[];
extern void stage_stopCameraAnim(void);
extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);
extern void menu_createItemTask(void (*fn)(void), int b, signed char c, int d, int e, int f);
extern void scene_createGalleryItemTask(void (*fn)(void), int a1, signed char a2, int a3, int t0,
                         int t1, int t2, int t3, int s0, int s8);
extern void scene_GalleryListItemTask(void);
extern void scene_GalleryMenu(void);

/* desc: Gallery thumbnail list screen that builds the item tasks, pages through entries and opens the viewer. */
void scene_GallerySelect(void)
{
    int s0;

    switch (g_1dde818) {
    case 0:
        menu_createBackdropTask();
        g_1dde808 = 0;
        g_1dde800 = 0;
        g_1dde7f8 = 0;
        g_1dde818 += 1;
        break;
    case 1:
        if (!(g_1dde7d0 & 3)) {
            switch (g_1dde7c8) {
            case 0:
                menu_createItemTask(scene_GalleryListItemTask, 1, g_1dde7c8, 640, 80, 320);
                g_1dde7c8 += 1;
                break;
            case 1:
            case 2:
                s0 = (g_1dde7c8 - 1) * 3;
                scene_createGalleryItemTask(scene_GalleryListItemTask, 0, g_1dde7c8, -288, 128, 0, s0, s0 + 1, s0 + 2, 0);
                scene_createGalleryItemTask(scene_GalleryListItemTask, 1, g_1dde7c8 + 1, 608, 128, 320, s0 + 3, s0 + 4, s0 + 5, 0);
                g_1dde7c8 += 2;
                break;
            case 3:
            case 4:
                s0 = (g_1dde7c8 - 1) * 3;
                scene_createGalleryItemTask(scene_GalleryListItemTask, 0, g_1dde7c8, -288, 216, 24, s0, s0 + 1, s0 + 2, 0);
                scene_createGalleryItemTask(scene_GalleryListItemTask, 1, g_1dde7c8 + 1, 608, 216, 344, s0 + 3, s0 + 4, s0 + 5, 0);
                g_1dde7c8 += 2;
                break;
            case 5:
            case 6:
                s0 = (g_1dde7c8 - 1) * 3;
                scene_createGalleryItemTask(scene_GalleryListItemTask, 0, g_1dde7c8, -288, 304, 0, s0, s0 + 1, s0 + 2, 0);
                scene_createGalleryItemTask(scene_GalleryListItemTask, 1, g_1dde7c8 + 1, 608, 304, 320, s0 + 3, s0 + 4, s0 + 5, 1);
                g_1dde7c8 += 2;
                break;
            case 7:
                menu_createItemTask(scene_GalleryListItemTask, 0, 7, -288, 400, 64);
                g_1dde7c8 += 1;
                break;
            case 8:
                menu_createItemTask(scene_GalleryListItemTask, 1, 8, 640, 400, 480);
                g_1dde7c8 += 1;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2) && g_1dde7c8 >= 9) {
            task_create(scene_GalleryCursorTask, s_404f08, 0, 0, 0);
            g_1dde810 = 0;
            g_1dde818 += 1;
        }
        g_1dde7d0 += 1;
        break;
    case 2:
        if (g_1dde7d0 < 85) {
            if (++g_1dde7d0 == 85)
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
            case 2:
                s0 = (g_1dde7c8 - 1) * 3;
                scene_createGalleryItemTask(scene_GalleryListItemTask, 0, g_1dde7c8, -288, 128, 0, s0, s0 + 1, s0 + 2, 0);
                scene_createGalleryItemTask(scene_GalleryListItemTask, 1, g_1dde7c8 + 1, 608, 128, 320, s0 + 3, s0 + 4, s0 + 5, 0);
                g_1dde7c8 += 2;
                break;
            case 3:
            case 4:
                s0 = (g_1dde7c8 - 1) * 3;
                scene_createGalleryItemTask(scene_GalleryListItemTask, 0, g_1dde7c8, -288, 216, 24, s0, s0 + 1, s0 + 2, 0);
                scene_createGalleryItemTask(scene_GalleryListItemTask, 1, g_1dde7c8 + 1, 608, 216, 344, s0 + 3, s0 + 4, s0 + 5, 0);
                g_1dde7c8 += 2;
                break;
            case 5:
            case 6:
                s0 = (g_1dde7c8 - 1) * 3;
                scene_createGalleryItemTask(scene_GalleryListItemTask, 0, g_1dde7c8, -288, 304, 0, s0, s0 + 1, s0 + 2, 0);
                scene_createGalleryItemTask(scene_GalleryListItemTask, 1, g_1dde7c8 + 1, 608, 304, 320, s0 + 3, s0 + 4, s0 + 5, 1);
                g_1dde7c8 += 2;
                break;
            case 0:
            case 7:
            case 8:
                g_1dde7c8 += 1;
                break;
            }
        }
        if (g_1dde810 & 2) {
            task_create(scene_GalleryCursorTask, s_404f08, 0, 0, 0);
            g_1dde810 = 0;
            g_1dde818 = 2;
        }
        break;
    case 9:
        if ((g_1dde810 & 1) && (g_1dde810 & 2) && (g_1dde810 & 4)) {
            g_1ddea60 = 2;
            scene_setCurrent((int)scene_GalleryViewer);
            g_1dde818 = 0;
            gfx_queueUiQuad(0, -16, -1, 640, 480, 0, 0, 16, 16, *(unsigned char *)&g_1dde7e8, 0, 0);
            g_1dde820 = 18;
        }
        break;
    case 10:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            scene_setCurrent((int)scene_GalleryMenu);
            g_1dde820 = 14;
            g_1dde818 = 0;
            g_1dde800 = 1;
            if (!g_1ddea78)
                g_1dde800 = 0;
            scene_GalleryInit();
        }
        break;
    }
}
