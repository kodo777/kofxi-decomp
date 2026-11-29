#include "symbols.h"

extern int FUN_001559f0(int a);

/* obj_scriptOpAddParentVar 0x32B690, 80 bytes */
/* desc: Script opcode that adds a value to one of the parent's script variables. */
int obj_scriptOpAddParentVar(unsigned short *p, int b, int c)
{
    unsigned short idx = p[0];
    unsigned short val = p[1];
    unsigned short *q = (unsigned short *)(FUN_001559f0(c) + idx * 2 + 0x242);
    *q += val;
    return 2;
}
