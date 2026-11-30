#include "symbols.h"

extern short *director_getCtrlSlot(int a, int b);

/* director_setCtrlHidden 0x323510, 48 bytes */
/* desc: Sets the control slot flag that makes its sprites skip drawing. */
void director_setCtrlHidden(int a0, short a1, int a2)
{
    short *p = director_getCtrlSlot(a0, a2);
    p[5] = a1;
}
