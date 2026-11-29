#include "symbols.h"

extern int FUN_00142270(int obj);
extern int FUN_00143850(int p, unsigned short v);

/* desc: Script command that jumps when the owner's byte at +0x281 has any of the given bits. */
int bullet_cmdJumpIfOwnerFlags281(unsigned short *p, int obj)
{
    unsigned short a = p[0];
    unsigned short b = p[1];
    unsigned char f = *(unsigned char *)(FUN_00142270(obj) + 641);
    if (f & b) {
        FUN_00143850(obj, a);
    }
    return 2;
}
