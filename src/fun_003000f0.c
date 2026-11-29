#include "symbols.h"
extern void FUN_002fda10(void);

extern void FUN_0011ee38(int, int, int *, int *, int);
extern void FUN_001284a8(char *, ...);
extern void FUN_002099d0(void (*)(void));
extern char s_403150[];

/* save_bootCheckData 0x3000F0, 384 bytes */
/* desc: Boot load state that looks for existing save data, offering to load it or reporting the free space situation. */
void save_bootCheckData(void)
{
    int c;
    int b;
    int a;

    FUN_0011ee38(0, 0, &a, &b, 0);
    FUN_0011ed18(0, 0, &c);
    if (a != 2) {
        menu_showChoiceDefaultSecond(0, 0, (void (*)(void))(int)save_bootCheckData);
        return;
    }
    switch (c) {
    case -1:
        menu_showChoiceDefaultFirst(0x23, save_bootRecheckCard, 0);
        return;
    case 0:
        break;
    case -2:
        FUN_002099d0(FUN_002fda10);
        return;
    default:
        menu_showChoiceDefaultSecond(0, 0, (void (*)(void))(int)save_bootDetectCard);
        return;
    }
    FUN_001284a8(s_403150, s_4030e0);
    FUN_0011f028(0, 0, s_4030e0, 0, -1, 0);
    FUN_0011ed18(0, 0, &c);
    if (c > 0) {
        menu_showChoiceDefaultFirst(0x13, save_bootRecheckCard, 0);
    } else if (b < 0xE1) {
        menu_showChoiceDefaultSecond(1, 0, (void (*)(void))(int)save_bootDetectCard);
    } else {
        FUN_002099d0(FUN_002fda10);
    }
}
