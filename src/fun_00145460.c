#include "symbols.h"

extern int FUN_00142270(int obj);

/* bullet_cmdSetOwnerVar 0x145460, 80 bytes */
/* desc: Script command that sets one of the owner's script variables. */
int bullet_cmdSetOwnerVar(unsigned short *p, int obj)
{
    unsigned short a = p[0];
    unsigned short b = p[1];
    *(unsigned short *)(FUN_00142270(obj) + a * 2 + 1030) = b;
    return 2;
}
