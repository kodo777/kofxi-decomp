#include "symbols.h"

extern int obj_scriptRequest(char *obj, unsigned short v);

/* fun_0032c6f0 0x32C6F0, 80 bytes */
int FUN_0032c6f0(unsigned short *p, char *obj)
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
