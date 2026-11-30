#include "symbols.h"

extern int obj_scriptRequest(char *obj, unsigned short v);
extern char *task_getParentWork(int r);

/* obj_scriptOpJumpIfParentSwitched 0x32AF80, 112 bytes */
/* desc: Script opcode that, outside the first pass of a step, switches script when the parent has just switched its script. */
int obj_scriptOpJumpIfParentSwitched(unsigned short *a, unsigned char *b, int r)
{
    if (!(b[0x274] & 2)) {
        unsigned short v = a[0];
        if (*(int *)(task_getParentWork(r) + 0x2c0) & 1) {
            obj_scriptRequest((char *)b, v);
        }
    }
    return 1;
}

/* desc: Script opcode stub that only consumes six operand words. */
int obj_scriptOpSkip6Args(void)
{
    return 6;
}
