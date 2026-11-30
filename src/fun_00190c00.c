#include "symbols.h"

/* hud_killStockCtrls 0x190C00, 128 bytes */
/* desc: Kills one side's four director controls that the side gauge task shows for its stock level. */
void hud_killStockCtrls(int a)
{
    if (a == 0) {
        director_killCtrlTask(61, 2);
        director_killCtrlTask(64, 2);
        director_killCtrlTask(62, 2);
        director_killCtrlTask(65, 2);
    } else {
        director_killCtrlTask(69, 2);
        director_killCtrlTask(72, 2);
        director_killCtrlTask(70, 2);
        director_killCtrlTask(73, 2);
    }
}
