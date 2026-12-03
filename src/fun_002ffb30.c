#include "symbols.h"

extern void FUN_0011ee38(int a, int b, int *c, int *d, int *e);
extern void FUN_002099d0(void (*fn)(void));
extern char g_1cb0c28;

/* save_autoCheckCard 0x2FFB30, 560 bytes */
/* desc: Autosave state that verifies card type, format and free space before moving on to the write notice. */
void save_autoCheckCard(void)
{
    int i;
    int r, a, b, c;
    char buf[112];

    for (i = 0;;) {
        FUN_0011ee38(0, 0, &a, &b, &c);
        FUN_0011ed18(0, 0, &r);
        switch (r) {
        case -1:
        case -2:
            if (a != 2) {
                menu_showMessageConfirm(9, save_autoAskDisable);
                return;
            }
            if (c == 0) {
                if (++i < 5) continue;
                menu_showChoiceDefaultSecond(2, FUN_002ff960, save_autoAskDisable);
                return;
            }
            g_1cb0c28 = 1;
            menu_showChoiceDefaultSecond(12, (void (*)(void))(int)save_autoCheckExistingData, (void (*)(void))(int)save_autoAskDisable);
            return;
        case 0:
            if (a != 2) {
                menu_showMessageConfirm(9, save_autoAskDisable);
                return;
            }
            if (c == 0) {
                if (++i < 5) continue;
                menu_showChoiceDefaultSecond(2, FUN_002ff960, save_autoAskDisable);
                return;
            }
            {
                if (b < 225) {
                    FUN_0011f028(0, 0, s_4030e0, 0, 1, buf);
                    FUN_0011ed18(0, 0, &r);
                    if (r > 0) {
                        int v = save_getExistingSizeKb();
                        if (v >= 0 && v + b < 225) {
                            menu_showMessageConfirm(10, save_autoAskDisable);
                            return;
                        }
                        FUN_002099d0(save_autoShowSaving);
                        return;
                    }
                    menu_showMessageConfirm(10, save_autoAskDisable);
                    return;
                }
                FUN_002099d0(save_autoShowSaving);
                return;
            }
        default:
            menu_showMessageConfirm(9, save_autoAskDisable);
            return;
        }
    }
    menu_showChoiceDefaultSecond(2, FUN_002ff960, save_autoAskDisable);
}
