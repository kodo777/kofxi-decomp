#include "symbols.h"

extern int *FUN_00321f90(void);

/* FUN_00323b70 0x323B70, 48 bytes */
int FUN_00323b70(void)
{
    return *FUN_00321f90() != 0;
}
