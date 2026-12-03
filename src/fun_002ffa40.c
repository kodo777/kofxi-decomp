#include "symbols.h"
extern void FUN_0011f348(int a, int b);
extern void FUN_0011ed18(int a, int b, int *out);
extern void save_autoAskDisable(void);

/* fun_002ffa40 0x2FFA40, 112 bytes */
/* desc: Formats the memory card during autosave and shows the success or failure message. */
void save_autoFormatCard(void)
{
    int v;

    FUN_0011f348(0, 0);
    FUN_0011ed18(0, 0, &v);
    if (v == 0) {
        menu_showMessageTimed(4, save_autoShowSaving);
        return;
    }
    menu_showMessageConfirm(22, save_autoAskDisable);
}
