#include "symbols.h"

extern unsigned short *FUN_00321f90(void);

/* director_getCtrlSignal 0x323860, 48 bytes */
/* desc: Returns the signal value of a control slot, or 0xffff when the slot lookup fails. */
int director_getCtrlSignal(void)
{
    unsigned short *p = FUN_00321f90();
    return p ? p[8] : 0xffff;
}
