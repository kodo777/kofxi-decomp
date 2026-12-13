#include "symbols.h"

extern unsigned short *director_getCtrlSlot(int a, int b);

/* director_getCtrlSignal 0x323860, 48 bytes */
/* desc: Returns the signal value of a control slot, or 0xffff when the slot lookup fails. */
int director_getCtrlSignal(int a, int b)
{
    unsigned short *p = director_getCtrlSlot(a, b);
    return p ? p[8] : 0xffff;
}
