#include "symbols.h"

/* fun_0032ac70 0x32AC70, 112 bytes */
/* desc: Script opcode that creates a child scripted object. */
int obj_scriptOpSpawnChild(unsigned short *p, unsigned char *q, int r)
{
    if (q[0x274] & 2) {
        obj_createScriptTask(p[0], p[1], p[2], (short)p[3], (short)p[4], r);
    }
    return 5;
}

/* desc: Script opcode that does nothing and returns zero. */
int obj_scriptOpNop(void)
{
    return 0;
}

/* desc: Script opcode that clears the object's script frame counter. */
int obj_scriptOpResetFrameCount(void *a, short *b)
{
    b[0x11e] = 0;
    return 0;
}
