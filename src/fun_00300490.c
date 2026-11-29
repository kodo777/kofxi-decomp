#include "symbols.h"
extern void FUN_002fda10(void);

extern void FUN_0011ee38(int a, int b, int *c, int d, int *e);
extern void FUN_002099d0(void (*f)(void));
extern char g_1cb0c20;

/* save_argBootDetectCard 0x300490, 352 bytes */
/* desc: Card query state of the boot-argument load flow. */
void save_argBootDetectCard(void)
{
    int a, b, c;
    int i;

    i = 0;
loop:
    FUN_0011ee38(0, 0, &a, 0, &b);
    FUN_0011ed18(0, 0, &c);
    if (a != 0) {
        g_1cb0c20 = 1;
    }
    if (a != 2) {
        menu_showChoiceDefaultSecond(0, 0, (void (*)(void))(int)save_startArgBootLoadFlow);
        return;
    }
    switch (c) {
    case 0:
    case -1:
        if (a != 2) {
            menu_showChoiceDefaultSecond(0, 0, (void (*)(void))(int)save_argBootDetectCard);
            return;
        }
        if (b == 0) {
            if (++i < 5) {
                goto loop;
            }
            FUN_002099d0(FUN_002fda10);
            return;
        }
        FUN_002099d0(save_argBootCheckData);
        return;
    case -2:
        if (a == 2) {
            FUN_002099d0(FUN_002fda10);
            return;
        }
        menu_showChoiceDefaultSecond(0, 0, (void (*)(void))(int)save_argBootDetectCard);
        return;
    default:
        menu_showChoiceDefaultSecond(0, 0, (void (*)(void))(int)save_argBootDetectCard);
        return;
    }
}
