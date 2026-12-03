#include "symbols.h"
extern void FUN_002fda10(void);
extern void FUN_0011ee38(int a, int b, int *c, int *d, int e);
extern void save_autoAskDisable(void);
extern char g_9cb288;
extern char g_1cb0c28;
extern void FUN_002099d0(void (*f)(void));

/* save_autoDisableExit 0x2FF940, 256 bytes */
/* desc: Turns the autosave flag off and leaves the autosave flow. */
void save_autoDisableExit(void)
{
    g_9cb288 = 0;
    FUN_002099d0(FUN_002fda10);
}

void FUN_002ff960(void)
{
    int a;
    int b;

    FUN_0011ee38(0, 0, &a, 0, 0);
    FUN_0011ed18(0, 0, &b);
    if (a != 2) {
        menu_showMessageConfirm(33, save_autoAskDisable);
    } else if (b == -1) {
        g_1cb0c28 = 1;
        menu_showChoiceDefaultSecond(12, (void (*)(void))(int)save_autoCheckExistingData, (void (*)(void))(int)save_autoDisableExit);
    } else if (b == -2) {
        g_1cb0c28 = 1;
        menu_showChoiceDefaultSecond(12, (void (*)(void))(int)save_autoCheckExistingData, (void (*)(void))(int)save_autoDisableExit);
    } else {
        menu_showMessageBrief(3, save_autoFormatCard);
    }
}
