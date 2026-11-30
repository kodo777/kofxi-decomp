#include "symbols.h"

extern unsigned short *director_getCtrlSlot(void);

/* director_getCtrlSignal 0x323860, 48 bytes */
/* desc: Returns the signal value of a control slot, or 0xffff when the slot lookup fails. */
int director_getCtrlSignal(void)
{
    unsigned short *p = director_getCtrlSlot();
    return p ? p[8] : 0xffff;
}
