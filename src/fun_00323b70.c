#include "symbols.h"

extern int *director_getCtrlSlot(int a, int b);

/* director_isCtrlActive 0x323B70, 48 bytes */
/* desc: Returns true when a control slot is occupied. */
int director_isCtrlActive(int a, int b)
{
    return *director_getCtrlSlot(a, b) != 0;
}
