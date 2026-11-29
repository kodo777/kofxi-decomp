#include "symbols.h"

/* FUN_00191c00 0x191C00, 64 bytes */
void FUN_00191c00(int a)
{
    if (a) {
        director_createCtrlTask(4, 1, 2);
    } else {
        director_createCtrlTask(3, 1, 2);
    }
}
