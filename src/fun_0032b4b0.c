#include "symbols.h"

/* obj_scriptOpAddVar 0x32B4B0, 48 bytes */
/* desc: Script opcode that adds a value to one of the object's script variables. */
int obj_scriptOpAddVar(unsigned short *a, unsigned short *b)
{
    unsigned short i = a[0];
    unsigned short n = a[1];
    b[i + 0x121] += n;
    return 2;
}
