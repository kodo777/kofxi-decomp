#include "symbols.h"

/* FUN_00191b10 0x191B10, 80 bytes */
void FUN_00191b10(int a)
{
    switch (a) {
    case 0:
        director_createCtrlTask(5, 1, 2);
        break;
    case 1:
        director_createCtrlTask(6, 1, 2);
        break;
    }
}
