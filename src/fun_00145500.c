#include "symbols.h"

extern int FUN_00142270(int obj);

/* bullet_cmdSubOwnerVar 0x145500, 80 bytes */
/* desc: Script command that subtracts from one of the owner's script variables. */
int bullet_cmdSubOwnerVar(unsigned short *p, int obj)
{
    unsigned short a = p[0];
    unsigned short b = p[1];
    unsigned short *q = (unsigned short *)(FUN_00142270(obj) + a * 2);
    q[515] -= b;
    return 2;
}
