#include "symbols.h"
extern void menu_createItemTask(void (*fn)(), int a, signed char b, int c, int d, int e);
extern void menu_createLastItemTask(void (*fn)(), int a, signed char b, int c, int d, int e);
extern void scene_RecordsItemTask();

/* scene_Records 0x335420, 672 bytes */
/* desc: Shows one ranking table with ten entries in two columns and returns to the records menu on a button press. */
void scene_Records(void)
{
    int st;

    st = g_1dde818;
    switch (st) {
    case 0:
        menu_createBackdropTask();
        g_1dde818++;
        break;
    case 1:
        if (!(g_1dde7d0 & 3) && g_1dde7c8 < 12) {
            switch (g_1dde7c8) {
            case 0:
                menu_createItemTask(scene_RecordsItemTask, 1, 0, -128, 48, 344);
                g_1dde7c8++;
                break;
            case 1: case 2: case 3: case 4: case 5:
                menu_createItemTask(scene_RecordsItemTask, 0, g_1dde7c8, -288, (g_1dde7c8 - 1) * 64 + 80, 40);
                g_1dde7c8++;
                break;
            case 6: case 7: case 8: case 9: case 10:
                menu_createItemTask(scene_RecordsItemTask, 1, g_1dde7c8, 640, (g_1dde7c8 - 6) * 64 + 80, 320);
                g_1dde7c8++;
                break;
            case 11:
                menu_createLastItemTask(scene_RecordsItemTask, 1, 11, 640, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818++;
        }
        g_1dde7d0++;
        break;
    case 2:
        if (menu_checkButtonWithSound(0x2000, 3)) {
            g_1dde818 = 4;
            g_1dde810 = 0;
        } else if (menu_checkButtonWithSound(0x4000, 3)) {
            g_1dde818 = 4;
            g_1dde810 = 0;
        }
        break;
    case 4:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            scene_setCurrent((int)scene_RecordsMenu);
            g_1dde820 = 7;
            g_1dde800 = g_1dde808;
            g_1dde818 = 0;
        }
        break;
    }
}
