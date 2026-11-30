#include "symbols.h"

extern int task_getParentWork(int a);

/* obj_scriptOpSetParentVar 0x32B640, 80 bytes */
/* desc: Script opcode that sets one of the parent's script variables. */
int obj_scriptOpSetParentVar(unsigned short *p, int b, int c)
{
    unsigned short idx = p[0];
    unsigned short val = p[1];
    *(unsigned short *)(task_getParentWork(c) + idx * 2 + 0x242) = val;
    return 2;
}
