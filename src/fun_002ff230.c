#include "symbols.h"

extern unsigned char g_1cb0c20;
extern void FUN_0011ee38(int a, int b, int *c, int d, int *e);
extern void FUN_002099d0(void (*f)(void));

#define FP(f) ((void (*)(void))(int)(f))

/* save_readAskStart 0x2FF230, 32 bytes */
/* desc: Load flow state that shows the initial choice message leading to the card check. */
void save_readAskStart(void)
{
    menu_showChoiceDefaultSecond(34, FUN_002ff250, 0);
}

/* FUN_002ff250 0x2FF250 */
void FUN_002ff250(void)
{
    int i;
    int c;
    int d;
    int b;

    i = 0;
    do {
        FUN_0011ee38(0, 0, &c, 0, &d);
        FUN_0011ed18(0, 0, &b);
        if (c != 2) {
            g_1cb0c20 = 1;
            menu_showMessageConfirm(16, FP(save_readAskStart));
            return;
        }
        switch (b) {
        case -1:
            if (g_1cb0c20 != 0) {
                menu_showChoiceDefaultSecond(35, FUN_002ff250, 0);
                return;
            } else {
                g_1cb0c20 = 1;
            }
        case 0:
            if (d == 0) {
                i++;
                if (i < 5)
                    continue;
                menu_showMessageConfirm(15, save_readAskStart);
                return;
            }
            FUN_002099d0(save_readCheckData);
            return;
        case -2:
            if (g_1cb0c20 != 0) {
                menu_showChoiceDefaultSecond(35, FUN_002ff250, 0);
            } else {
                g_1cb0c20 = 1;
                continue;
            }
            return;
        default:
            menu_showMessageConfirm(16, FP(save_readAskStart));
            return;
        }
    } while (1);
}
