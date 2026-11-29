#include "symbols.h"
extern void FUN_002ff470(void);
extern void FUN_002099d0(void (*)(void));

/* save_readCheckData 0x2FF3D0, 160 bytes */
/* desc: Checks that save data exists on the card before continuing to load it. */
void save_readCheckData(void)
{
    int v;

    FUN_0011f028(0, 0, s_4030e0, 0, -1, 0);
    FUN_0011ed18(0, 0, &v);
    if (v < -10) {
        menu_showMessageConfirm(17, save_readAskStart);
        return;
    }
    if (v <= 0) {
        menu_showMessageConfirm(15, save_readAskStart);
        return;
    }
    FUN_002099d0(FUN_002ff470);
}
