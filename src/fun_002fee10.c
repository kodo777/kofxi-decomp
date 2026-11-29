#include "symbols.h"

extern void FUN_0011ee38(int a, int b, int *c, int d, int e);

/* save_writeFormatStart 0x2FEE10, 208 bytes */
/* desc: Rechecks the card and shows the formatting notice before formatting, or reports an error. */
void save_writeFormatStart(void)
{
    int r;
    int s = 0;

    FUN_0011ee38(0, 0, &r, 0, 0);
    FUN_0011ed18(0, 0, &s);
    if (r != 2) {
        menu_showMessageConfirm(33, save_writeAskStart);
    } else if (s == -1) {
        menu_showChoiceDefaultSecond(32, FUN_002fec70, 0);
    } else if (s == -2) {
        menu_showChoiceDefaultSecond(32, FUN_002fec70, 0);
    } else {
        menu_showMessageBrief(3, save_writeFormatCard);
    }
}
