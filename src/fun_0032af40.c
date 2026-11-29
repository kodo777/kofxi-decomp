#include "symbols.h"

extern int obj_scriptRequest(char *obj, unsigned short v);

/* obj_scriptOpJumpAfterFrames 0x32AF40, 64 bytes */
/* desc: Script opcode that switches script once the script frame counter reaches the given count. */
int obj_scriptOpJumpAfterFrames(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    if (*(unsigned short *)(b + 0x23c) >= a[1]) {
        obj_scriptRequest(b, v);
    }
    return 2;
}
