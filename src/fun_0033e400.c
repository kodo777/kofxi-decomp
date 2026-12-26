#include "symbols.h"

extern void (*g_3d3790[])(void);
extern unsigned char g_3d37a0[];
extern signed char menu_stepSelectionVertical(signed char cur, signed char n);
extern void menu_createItemTask(int fn, char kind, char item, short x, int y, int w);
extern void FUN_00301ae0(int, int);
extern void stage_playCameraAnimOnce(void);
extern void stage_stopCameraAnim(void);
extern void FUN_00340fb0(void);
extern void scene_MainMenu(void);

/* FUN_0033e400 0x33E400, 912 bytes */
/* desc: Gallery menu scene: backdrop and viewer reset, the four items brought in one by one, cursor over them (circle opens the
 * picked viewer or, on item 3, leaves; triangle leaves), then the chosen scene once both item animations are done. */
void FUN_0033e400(void)
{
    switch (g_1dde818) {
    case 0:
        menu_createBackdropTask();
        g_1dde7f8 = (g_1dde808 = 0);
        FUN_00340fb0();
        g_1dde818++;
        break;
    case 1:
        if (((g_1dde7d0 & 3) == 0) && (g_1dde7c8 < 4)) {
            switch (g_1dde7c8) {
            case 0:
            case 1:
            case 2:
                menu_createItemTask((int)scene_GalleryItemTask, 0, g_1dde7c8, -0x120, (g_1dde7c8 * 32) + 0xC0, 0x20);
                g_1dde7c8++;
                break;
            case 3:
                menu_createItemTask((int)scene_GalleryItemTask, 1, 3, 0x280, 0x190, 0x1E0);
                ++g_1dde7c8;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818++;
        }
        if (g_1dde7d0 <= 84) {
            g_1dde7d0++;
            if (0x55 == g_1dde7d0) {
                stage_stopCameraAnim();
            }
        }
        g_1dde7d0++;
        break;
    case 2:
        if (((int)g_1dde7d0) <= 84) {
            g_1dde7d0++;
            if (0x55 == g_1dde7d0) {
                stage_stopCameraAnim();
            }
        }
        g_1dde808 = (g_1dde800 = menu_stepSelectionVertical(g_1dde800, 4));
        if (menu_checkButtonWithSound(0x2000, 3)) {
            g_1dde818 = 3;
            if (g_1dde808 == 3) {
                g_1dde818 = 4;
            } else {
                FUN_00301ae0(g_1dde808, 12);
            }
            g_1dde810 = 0;
        } else if (menu_checkButtonWithSound(0x4000, 3)) {
            g_1dde818 = 4;
            g_1dde810 = 0;
        }
        break;
    case 3:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            scene_setCurrent((int)g_3d3790[(int)g_1dde808]);
            g_1dde820 = *(g_1dde808 + g_3d37a0);
            g_1ddea78 = g_1dde808;
            g_1ddea60 = 1;
            g_1dde818 = (g_1ddea68 = 0);
        }
        break;
    case 4:
        if ((1 & g_1dde810) && ((int)(g_1dde810 & 2))) {
            scene_setCurrent((int)scene_MainMenu);
            g_1dde820 = 0;
            g_1dde800 = 4;
            g_1dde7f8 = 1;
            g_1dde818 = 9;
            stage_playCameraAnimOnce();
        }
        break;
    }
}
