#include "symbols.h"

/* FUN_00190c00 0x190C00, 128 bytes */
void FUN_00190c00(int a)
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
