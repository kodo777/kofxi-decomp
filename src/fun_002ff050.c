#include "symbols.h"

extern void FUN_0011ee38(int a, int b, int *c, int *d, int *e);

/* save_writeCheckCard 0x2FF050, 352 bytes */
/* desc: Verifies card type, format and free space, then shows the saving notice. */
void save_writeCheckCard(void)
{
    int c, e, b, d;

    FUN_0011ee38(0, 0, &c, &d, &e);
    FUN_0011ed18(0, 0, &b);
    if (c != 2) {
        menu_showMessageConfirm(9, save_writeAskStart);
    } else if ((unsigned)(b + 2) < 2) {
        menu_showChoiceDefaultSecond(32, FUN_002fec70, 0);
    } else if (e == 0) {
        menu_showChoiceDefaultSecond(2, save_writeFormatStart, 0);
    } else {
        int r;
        if (d < 225) {
            FUN_0011f028(0, 0, s_4030e0, 0, -1, 0);
            FUN_0011ed18(0, 0, &b);
            if (b <= 0) {
                menu_showMessageConfirm(10, save_writeAskStart);
                return;
            }
            r = save_getExistingSizeKb();
            if (r >= 0 && r + d < 225) {
                menu_showMessageConfirm(10, save_writeAskStart);
                return;
            }
        }
        menu_showMessageBrief(7, save_writeFiles);
    }
}
