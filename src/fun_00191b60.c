#include "symbols.h"

/* FUN_00191b60 0x191B60, 80 bytes */
void FUN_00191b60(int a)
{
    switch (a) {
    case 0:
        director_createCtrlTask(75, 1, 2);
        break;
    case 1:
        director_createCtrlTask(77, 1, 2);
        break;
    }
}
