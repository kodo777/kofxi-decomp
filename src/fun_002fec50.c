#include "symbols.h"
extern void save_buildFile(void);
extern void FUN_0011ee38(int a, int b, int *c, int d, int *e);
extern void FUN_002099d0(void (*fn)(void));
extern unsigned char g_1cb0c20;

/* save_writeAskStart 0x2FEC50, 448 bytes */
/* desc: Save flow state that shows the initial choice message leading to the card check. */
void save_writeAskStart(void)
{
    menu_showChoiceDefaultSecond(20, FUN_002fec70, 0);
}

void FUN_002fec70(void)
{
    int a;
    int b;
    int c;
    int i = 0;

    save_buildFile();
    while (1) {
        FUN_0011ee38(0, 0, &a, 0, &b);
        FUN_0011ed18(0, 0, &c);
        if (a != 2) {
            g_1cb0c20 = 1;
            menu_showMessageConfirm(9, (void (*)(void))(int)save_writeAskStart);
            return;
        } else {
            switch (c) {
            case -1:
                if (g_1cb0c20 != 0) {
                    menu_showChoiceDefaultSecond(32, FUN_002fec70, 0);
                    return;
                } else {
                    g_1cb0c20 = 1;
            case 0:
                    if (b == 0) {
                        i++;
                        if (i >= 5) {
                            menu_showChoiceDefaultSecond(2, (void (*)(void))(int)save_writeFormatStart, (void (*)(void))(int)save_writeAskStart);
                            return;
                        }
                        continue;
                    }
                    FUN_002099d0(save_writeCheckSpace);
                    return;
                }
            case -2:
                if (a == 2) {
                    if (g_1cb0c20 != 0) {
                        menu_showChoiceDefaultSecond(32, FUN_002fec70, 0);
                    } else {
                        g_1cb0c20 = 1;
                        continue;
                    }
                } else {
                    menu_showMessageConfirm(9, (void (*)(void))(int)save_writeAskStart);
                }
                g_1cb0c20 = 1;
                return;
            default:
                menu_showMessageConfirm(9, save_writeAskStart);
                return;
            }
        }
    }
}
