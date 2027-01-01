#include "symbols.h"

typedef struct TData {
    char pad[0x1c];
    int f1c;
} TData;


extern char s_404648[];
extern void scene_KeyConfigItemTask();   /* K&R-style, as its definition (0x332F20) */
extern void menu_createItemTask(void (*fn)(), int a, signed char b, int c, int d, int e);
extern void menu_createLastItemTask(void (*fn)(), int a, signed char b, int c, int d, int e);
extern void pause_createItemTask(void (*fn)(void), int v, int a, int b, int c, int d);
extern int g_1dde7f4;
extern signed char menu_moveCursorUpDown(signed char, signed char, signed char);
extern void FUN_0014e3f0(int, int);
extern int g_1dde7f0[];
extern unsigned char g_9cb250[];

/* scene_KeyConfig 0x332980, 1440 bytes */
/* desc: Two-player option screen that assigns a function to each of eight buttons per player and toggles vibration. */
void scene_KeyConfig(void)
{
    int e;
    unsigned short m;
    int n;
    unsigned short j;
    unsigned short i;

    switch (g_1dde818) {
    case 0:
        menu_createBackdropTask();
        g_1dde7f4 = 0;
        g_1dde7f0[0] = 0;
        g_1dde818++;
        break;
    case 1:
        if (!(g_1dde7d0 & 1) && g_1dde7c8 < 13) {
            for (i = 0; i < 2; i++) {
                switch (g_1dde7c8) {
                case 1: case 2: case 3: case 4: case 5:
                case 6: case 7: case 8: case 9: case 10:
                    task_create(scene_KeyConfigItemTask, s_404648, 0, 52, 0);
                    if (i == 0) {
                        pause_createItemTask(scene_KeyConfigItemTask, i, g_1dde7c8, -192, (g_1dde7c8 - 1) * 32 + 80, 96);
                    } else {
                        pause_createItemTask(scene_KeyConfigItemTask, i, g_1dde7c8, 640, (g_1dde7c8 - 1) * 32 + 80, 352);
                        g_1dde7c8++;
                    }
                    break;
                }
            }
            switch (g_1dde7c8) {
            case 0:
                menu_createItemTask(scene_KeyConfigItemTask, 1, 0, 640, 48, 352);
                g_1dde7c8++;
                break;
            case 11:
                menu_createLastItemTask(scene_KeyConfigItemTask, 0, 11, -512, 400, 192);
                g_1dde7c8++;
                break;
            case 12:
                menu_createItemTask(scene_KeyConfigItemTask, 1, 12, 640, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818++;
            g_1dde810 = 0;
            for (i = 0; i < 2; i++) {
                Task *t = task_create(scene_KeyConfigCursorTask, s_404648, 0, 52, 0);
                ((TData *)t->work)->f1c = i;
            }
        }
        g_1dde7d0++;
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            j = i;
            n = j + 1;
            m = ((unsigned short *)((char *)&g_9bea20 + j * 12))[1];
            g_1dde7f0[j] = (signed char)menu_moveCursorUpDown(g_1dde7f0[j], 10, n);
            if (m & 1) {
                FUN_0014e3f0(294, 0);
                pad_setDefaultKeyConfig(i);
            } else if (g_1dde7f0[j] < 8) {
                {
                    signed char *row = (signed char *)&g_9cb250[j * 9];
                    row[*(int *)((char *)g_1dde7f0 + j * 4)] = menu_moveCursorLeftRight(row[g_1dde7f0[j]], 13, n);
                }
            } else if (g_1dde7f0[j] == 8) {
                if (m & 0xa0) {
                    ((unsigned char *)g_9cb250)[j * 9 + 8] = menu_moveCursorLeftRight(((signed char *)g_9cb250)[j * 9 + 8], 2, n);
                    if (((unsigned char *)g_9cb250)[j * 9 + 8])
                        pad_startVibration(i, 20);
                } else if (m & 0x2000) {
                    FUN_0014e3f0(293, 0);
                    ((unsigned char *)g_9cb250)[j * 9 + 8] ^= 1;
                    if (((unsigned char *)g_9cb250)[j * 9 + 8])
                        pad_startVibration(i, 20);
                }
            }
            e = m & 0x2000;
            if ((e && g_1dde7f0[j] == 9) || (m & 0x4000)) {
                pad_resetKeyConfigState();
                if (e)
                    FUN_0014e3f0(294, 0);
                else
                    FUN_0014e3f0(318, 0);
                g_1dde818 = 3;
            }
        }
        break;
    case 3:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            scene_setCurrent((int)scene_OptionMenu);
            g_1dde820 = 1;
            g_1dde800 = 1;
            g_1dde7f8 = 0;
            g_1dde818 = 0;
        }
        break;
    }
}
