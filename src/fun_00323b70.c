#include "symbols.h"

extern int *FUN_00321f90(void);

/* director_isCtrlActive 0x323B70, 48 bytes */
/* desc: Returns true when a control slot is occupied. */
int director_isCtrlActive(void)
{
    return *FUN_00321f90() != 0;
}
