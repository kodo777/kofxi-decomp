#include "symbols.h"

void FUN_003003a0(void) {
    int v;
    v = FUN_002fe770();
    if (v > 0) {
        menu_showMessageTimed(14, 0);
        return;
    }
    FUN_0011f028(0, 0, s_4030e0, 0, -1, 0);
    FUN_0011ed18(0, 0, &v);
    if (v >= -10 && v <= 0) {
        menu_showMessageConfirm(15, FUN_002fff90);
        return;
    }
    menu_showMessageConfirm(17, FUN_002fff90);
}
