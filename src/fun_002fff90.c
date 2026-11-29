#include "symbols.h"
extern void FUN_002fda10(void);

extern void FUN_0011ee38(int a, int b, int *c, int d, int *e);
extern void FUN_002099d0(void (*fn)(void));
extern char g_1cb0c20;
/* save_bootDetectCard 0x2FFF90, 352 bytes */
/* desc: Boot load state that queries the memory card with retries and continues to the save data check. */
void save_bootDetectCard(void)
{
    int c, d, b;
    int n = 0;

    while (1) {
        FUN_0011ee38(0, 0, &c, 0, &d);
        FUN_0011ed18(0, 0, &b);
        if (c != 0) {
            g_1cb0c20 = 1;
        }
        if (c != 2) {
            menu_showChoiceDefaultSecond(0, 0, (void (*)(void))(int)save_bootDetectCard);
        } else {
            switch (b) {
            case 0:
            case -1:
                if (c != 2) {
                    menu_showChoiceDefaultSecond(0, 0, (void (*)(void))(int)save_bootDetectCard);
                } else {
                    if (d == 0) {
                        n++;
                        if (n < 5) {
                            continue;
                        }
                        FUN_002099d0(FUN_002fda10);
                    } else {
                        FUN_002099d0(save_bootCheckData);
                    }
                }
                break;
            case -2:
                if (c == 2) {
                    FUN_002099d0(FUN_002fda10);
                } else {
                    menu_showChoiceDefaultSecond(0, 0, (void (*)(void))(int)save_bootDetectCard);
                }
                break;
            default:
                menu_showChoiceDefaultSecond(0, 0, (void (*)(void))(int)save_bootDetectCard);
                break;
            }
        }
        break;
    }
}
