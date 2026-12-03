#include "symbols.h"
extern void FUN_0011ee38(int a, int b, int *c, int *d, int *e);
extern char s_4030e0[];
extern void save_autoAskDisable(void);

/* save_autoShowSaving 0x2FFD60, 368 bytes */
/* desc: Shows the saving notice and continues to the autosave write state. */
void save_autoShowSaving(void)
{
    menu_showMessageBrief(7, FUN_002ffd70);
}

void FUN_002ffd70(void)
{
    int a;
    int c;
    int d;
    int b;
    char buf[112];

    FUN_0011ee38(0, 0, &a, &b, &c);
    FUN_0011ed18(0, 0, &d);
    if (a != 2) {
        menu_showMessageConfirm(9, save_autoAskDisable);
    } else if (c == 0) {
        menu_showChoiceDefaultSecond(2, (void (*)(void))(int)FUN_002ff960, (void (*)(void))(int)save_autoAskDisable);
    } else {
        if (b < 225) {
            FUN_0011f028(0, 0, s_4030e0, 0, 1, buf);
            FUN_0011ed18(0, 0, &d);
            if (d <= 0) {
                menu_showMessageConfirm(10, save_autoAskDisable);
                return;
            }
            {
                int r = save_getExistingSizeKb();
                if (r >= 0 && r + b < 225) {
                    menu_showMessageConfirm(10, save_autoAskDisable);
                    return;
                }
            }
        }
        if (save_writeSysFiles()) {
            menu_showMessageTimed(8, 0);
        } else {
            menu_showMessageConfirm(11, save_autoAskDisable);
        }
    }
}
