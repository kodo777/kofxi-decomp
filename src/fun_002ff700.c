#include "symbols.h"
extern void save_buildFile(void);

extern void FUN_0011ee38(int a, int b, int *c, int d, int *e);
extern void FUN_002099d0(void (*fn)(void));
extern unsigned char g_1cb0c20;
extern unsigned char g_1cb0c28;

#define FP(f) ((void (*)(void))(int)(f))

/* save_autoDetectCard 0x2FF700, 576 bytes */
/* desc: Autosave state that queries the memory card, retries, and branches to the format, overwrite or write path or to an error
 * message. */
void save_autoDetectCard(void)
{
    int a, b, c;
    int i = 0;

    save_buildFile();
    do {
        FUN_0011ee38(0, 0, &a, 0, &b);
        FUN_0011ed18(0, 0, &c);
        if (a != 2) {
            g_1cb0c20 = 1;
            menu_showMessageConfirm(9, FP(save_autoAskDisable));
            return;
        }
        switch (c) {
        case -1:
            g_1cb0c28 = 1;
            if (g_1cb0c20 != 0) {
                menu_showChoiceDefaultSecond(12, FP(save_autoCheckExistingData), FP(save_autoAskDisable));
                return;
            }
            FUN_0011f028(0, 0, s_4030e0, 0, -1, 0);
            FUN_0011ed18(0, 0, &c);
            if (c > 0) {
                menu_showChoiceDefaultSecond(6, FP(save_autoCheckCard), FP(save_autoAskDisable));
                return;
            }
            g_1cb0c20 = 1;
        case 0:
            if (b == 0) {
                i++;
                if (i < 5)
                    continue;
                menu_showChoiceDefaultSecond(2, FP(FUN_002ff960), FP(save_autoAskDisable));
                return;
            }
            if (g_1cb0c28 != 0) {
                FUN_002099d0(FP(save_autoCheckExistingData));
                return;
            }
            FUN_002099d0(FP(save_autoCheckCard));
            return;
        case -2:
            if (a == 2) {
                if (g_1cb0c20 != 0) {
                    g_1cb0c28 = 1;
                    menu_showChoiceDefaultSecond(12, FP(save_autoDetectCard), FP(save_autoAskDisable));
                } else {
                    g_1cb0c20 = 1;
                    continue;
                }
                return;
            } else {
                menu_showMessageConfirm(9, FP(save_autoAskDisable));
                return;
            }
        default:
            menu_showMessageConfirm(9, FP(save_autoAskDisable));
            return;
        }
    } while (1);
}
