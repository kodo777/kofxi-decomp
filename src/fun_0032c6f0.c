#include "symbols.h"

extern int obj_scriptRequest(char *obj, unsigned short v);

/* fun_0032c6f0 0x32C6F0, 80 bytes */
/* desc: Script op that jumps when a screen shake is active and its preset number equals the argument. */
int obj_scriptOpJumpIfShakePreset(unsigned short *p, char *obj)
{
    unsigned short a = p[0];
    unsigned short b = p[1];
    if (g_92f348 & 4) {
        if (g_92efdc == b) {
            obj_scriptRequest(obj, a);
        }
    }
    return 2;
}
