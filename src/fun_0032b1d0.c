#include "symbols.h"

extern int obj_scriptRequest(char *obj, unsigned short v);

/* obj_scriptOpJumpIfVelXAtLeast 0x32B1D0, 64 bytes */
/* desc: Script opcode that switches script when the X velocity is at or above the operand. */
int obj_scriptOpJumpIfVelXAtLeast(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    if (!(*(int *)(b + 0x10) < (a[1] << 16))) {
        obj_scriptRequest(b, v);
    }
    return 2;
}
