#include "symbols.h"

extern int *director_getCtrlSlot(void);

/* director_isCtrlActive 0x323B70, 48 bytes */
/* desc: Returns true when a control slot is occupied. */
int director_isCtrlActive(void)
{
    return *director_getCtrlSlot() != 0;
}
