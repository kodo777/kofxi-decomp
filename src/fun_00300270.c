#include "symbols.h"

extern void FUN_0011ee38(int a, int b, int *c, int d, int *e);

/* FUN_00300270 0x300270, 304 bytes */
void FUN_00300270(void)
{
    int a;
    int b;
    int c;
    int i;

    i = 0;
    do {
        FUN_0011ee38(0, 0, &a, 0, &b);
        FUN_0011ed18(0, 0, &c);
        if (a != 2) {
            menu_showMessageConfirm(16, FUN_002fff90);
            return;
        }
        switch (c) {
        case -1:
        case -2:
            menu_showChoiceDefaultFirst(35, (void (*)(void))(int)FUN_00300270, 0);
            return;
        case 0:
            if (a != 2) {
                menu_showMessageConfirm(16, FUN_002fff90);
                return;
            }
            if (b == 0) {
                i++;
                if (i >= 5) {
                    menu_showMessageConfirm(15, FUN_002fff90);
                    return;
                }
                continue;
            }
            menu_showMessageBrief(13, FUN_003003a0);
            return;
        default:
            menu_showMessageConfirm(16, FUN_002fff90);
            return;
        }
    } while (1);
}
