#include "symbols.h"

extern short *director_getCtrlSlot(int a, int b);

/* director_setCtrlOffset 0x323820, 64 bytes */
/* desc: Sets the x and y offset that a control slot adds to its sprites. */
void director_setCtrlOffset(int a0, short a1, short a2, int a3)
{
    short *p = director_getCtrlSlot(a0, a3);
    p[3] = a1;
    p[4] = a2;
}
