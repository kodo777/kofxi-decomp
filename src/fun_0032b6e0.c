#include "symbols.h"

extern int task_getParentWork(int a);

/* obj_scriptOpSubParentVar 0x32B6E0, 80 bytes */
/* desc: Script opcode that subtracts a value from one of the parent's script variables. */
int obj_scriptOpSubParentVar(unsigned short *p, int b, int c)
{
    unsigned short idx = p[0];
    unsigned short val = p[1];
    unsigned short *q = (unsigned short *)(task_getParentWork(c) + idx * 2 + 0x242);
    *q -= val;
    return 2;
}
