#include "symbols.h"
#include "scene.h"

extern unsigned char g_9bda08;
extern int g_1ddea64;
extern int g_1ddea68;
extern int FUN_00128ef8(void);
extern void FUN_00301fd0(void);
extern void scene_Id307_A(void);
extern void scene_Id307_B(void);
extern void scene_Id307_C(void);
extern void scene_Id307_F(void);
extern void scene_Id307_G(void);

/* FUN_003424c0 0x3424C0, 448 bytes */
void FUN_003424c0(void)
{
    int sel = g_1ddea68 + g_1ddea64 * 9;
    int a;

    g_sides[0].b04 = 21.0 * FUN_00128ef8() / 2147483648.0;
    g_sides[1].b04 = 21.0 * FUN_00128ef8() / 2147483648.0;
    g_9bdb10 = 3;
    switch (sel) {
    case 0:
        g_9bda08 = 10;
        FUN_00156380((int)scene_Id307_G);
        break;
    case 1:
        g_9bda08 = 11;
        FUN_00156380((int)scene_Id307_F);
        break;
    case 2:
        g_9bda08 = 12;
        FUN_00156380((int)scene_Id307_B);
        break;
    case 3:
        FUN_00156380((int)scene_Id307_A);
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
        FUN_00156380((int)scene_Id307_C);
        break;
    }
    g_sides[0].b06 = 1;
    FUN_00301fd0();
}
