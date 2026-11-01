#include "symbols.h"

extern unsigned short *FUN_00321f90(void);

/* FUN_00323860 0x323860, 48 bytes */
int FUN_00323860(void)
{
    unsigned short *p = FUN_00321f90();
    return p ? p[8] : 0xffff;
}
