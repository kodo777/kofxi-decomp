#include "symbols.h"
extern int FUN_00128ef8(void);
#include "scene.h"

extern unsigned char g_9bda08;
extern int g_1ddea64;
extern int g_1ddea68;
extern void file_invalidateLoadCache(void);

/* scene_GalleryPlayDemo 0x3424C0, 448 bytes */
/* desc: Sets up the sides for the selected gallery demo entry and switches to the matching demo scene. */
void scene_GalleryPlayDemo(void)
{
    int sel = g_1ddea68 + g_1ddea64 * 9;
    int a;

    g_sides[0].b04 = (int)(21.0 * FUN_00128ef8() / 2147483648.0);
    g_sides[1].b04 = (int)(21.0 * FUN_00128ef8() / 2147483648.0);
    g_9bdb10 = 3;
    switch (sel) {
    case 0:
        g_9bda08 = 10;
        scene_setCurrent((int)scene_Id307_G);
        break;
    case 1:
        g_9bda08 = 11;
        scene_setCurrent((int)scene_Id307_F);
        break;
    case 2:
        g_9bda08 = 12;
        scene_setCurrent((int)scene_Id307_B);
        break;
    case 3:
        scene_setCurrent((int)scene_Id307_A);
        g_9bda08 = 13;
        break;
    default:
        a = sel - 4;
        if (a == 11)
            a = 13;
        g_sides[0].b04 = a;
        g_sides[1].b04 = a;
        g_9bda08 = 14;
        g_sceneId = 1;
        scene_setCurrent((int)scene_Id307_C);
        break;
    }
    g_sides[0].b06 = 1;
    file_invalidateLoadCache();
}
