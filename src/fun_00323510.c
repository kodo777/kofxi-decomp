#include "symbols.h"

extern short *FUN_00321f90(int a, int b);

/* director_setCtrlHidden 0x323510, 48 bytes */
/* desc: Sets the control slot flag that makes its sprites skip drawing. */
void director_setCtrlHidden(int a0, short a1, int a2)
{
    short *p = FUN_00321f90(a0, a2);
    p[5] = a1;
}
