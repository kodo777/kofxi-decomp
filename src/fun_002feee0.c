#include "symbols.h"
extern void FUN_0011f348(int a, int b);
extern void FUN_0011ed18(int a, int b, int *out);

/* fun_002feee0 0x2FEEE0, 112 bytes */
/* desc: Formats the memory card and shows the success or failure message. */
void save_writeFormatCard(void)
{
    int v;

    FUN_0011f348(0, 0);
    FUN_0011ed18(0, 0, &v);
    if (v == 0) {
        menu_showMessageTimed(4, save_writeCheckCard);
        return;
    }
    menu_showMessageConfirm(22, save_writeAskStart);
}
