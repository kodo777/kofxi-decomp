#include "symbols.h"

/* save_autoCheckExistingData 0x2FFAB0, 128 bytes */
/* desc: Autosave state that looks for existing save data and asks before overwriting it, otherwise continues to the card check. */
void save_autoCheckExistingData(void)
{
    int n;
    FUN_0011f028(0, 0, s_4030e0, 0, -1, 0);
    FUN_0011ed18(0, 0, &n);
    if (n > 0) {
        menu_showChoiceDefaultSecond(6, (void (*)(void))(int)save_autoCheckCard, (void (*)(void))(int)save_autoAskDisable);
    } else {
        FUN_002fdfa0(save_autoCheckCard);
    }
}
