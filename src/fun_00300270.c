#include "symbols.h"

extern void FUN_0011ee38(int a, int b, int *c, int d, int *e);

/* save_bootRecheckCard 0x300270, 304 bytes */
/* desc: Rechecks the card after the load is chosen and shows the loading notice before reading. */
void save_bootRecheckCard(void)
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
            menu_showMessageConfirm(16, save_bootDetectCard);
            return;
        }
        switch (c) {
        case -1:
        case -2:
            menu_showChoiceDefaultFirst(35, (void (*)(void))(int)save_bootRecheckCard, 0);
            return;
        case 0:
            if (a != 2) {
                menu_showMessageConfirm(16, save_bootDetectCard);
                return;
            }
            if (b == 0) {
                i++;
                if (i >= 5) {
                    menu_showMessageConfirm(15, save_bootDetectCard);
                    return;
                }
                continue;
            }
            menu_showMessageBrief(13, save_bootReadFiles);
            return;
        default:
            menu_showMessageConfirm(16, save_bootDetectCard);
            return;
        }
    } while (1);
}
