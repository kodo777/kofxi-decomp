#include "symbols.h"

/* desc: Reads the save files during boot and shows the success or failure message. */
void save_bootReadFiles(void) {
    int v;
    v = save_readSysFiles();
    if (v > 0) {
        menu_showMessageTimed(14, 0);
        return;
    }
    FUN_0011f028(0, 0, s_4030e0, 0, -1, 0);
    FUN_0011ed18(0, 0, &v);
    if (v >= -10 && v <= 0) {
        menu_showMessageConfirm(15, save_bootDetectCard);
        return;
    }
    menu_showMessageConfirm(17, save_bootDetectCard);
}
