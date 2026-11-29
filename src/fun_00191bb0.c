#include "symbols.h"

/* FUN_00191bb0 0x191BB0, 80 bytes */
void FUN_00191bb0(int a)
{
    switch (a) {
    case 0:
        director_createCtrlTask(0x4C, 1, 2);
        break;
    case 1:
        director_createCtrlTask(0x4E, 1, 2);
        break;
    }
}
