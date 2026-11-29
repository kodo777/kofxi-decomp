#include "symbols.h"

extern int obj_scriptRequest(char *obj, unsigned short v);

/* obj_scriptOpJumpIfVelYAtMost 0x32B210, 64 bytes */
/* desc: Script opcode that switches script when the Y velocity is at or below the operand. */
int obj_scriptOpJumpIfVelYAtMost(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    if (*(int *)(b + 0x14) <= (a[1] << 16)) {
        obj_scriptRequest(b, v);
    }
    return 2;
}
