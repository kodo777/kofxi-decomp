#include "symbols.h"

extern int obj_scriptRequest(char *obj, unsigned short v);

/* obj_scriptOpJumpIfVelYAtLeast 0x32B250, 64 bytes */
/* desc: Script opcode that switches script when the Y velocity is at or above the operand. */
int obj_scriptOpJumpIfVelYAtLeast(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    if (*(int *)(b + 0x14) >= (a[1] << 16)) {
        obj_scriptRequest(b, v);
    }
    return 2;
}
