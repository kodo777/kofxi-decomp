#include "symbols.h"
extern void FUN_0011ee38(int a, int b, int *c, int *d, int e);

/* save_writeCheckSpace 0x2FEF50, 256 bytes */
/* desc: Looks for existing save data and checks free space before asking to overwrite or continuing. */
void save_writeCheckSpace(void)
{
    int c;
    int b;
    int a;

    FUN_0011f028(0, 0, s_4030e0, 0, -1, 0);
    FUN_0011ed18(0, 0, &b);
    if (b > 0) {
        menu_showChoiceDefaultSecond(6, (void (*)(void))(int)save_writeCheckCard, (void (*)(void))(int)save_writeAskStart);
    } else {
        FUN_0011ee38(0, 0, &c, &a, 0);
        FUN_0011ed18(0, 0, &b);
        if (b == -5 || b < -10) {
            menu_showMessageConfirm(21, save_writeAskStart);
        } else if (a < 225) {
            menu_showMessageConfirm(10, save_writeAskStart);
        } else {
            save_writeCheckCard();
        }
    }
}
