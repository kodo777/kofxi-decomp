#include "symbols.h"

extern int FUN_0032a850(char *obj, unsigned short v);

/* fun_0032c6f0 0x32C6F0, 80 bytes */
int FUN_0032c6f0(unsigned short *p, char *obj)
{
    unsigned short a = p[0];
    unsigned short b = p[1];
    if (g_92f348 & 4) {
        if (g_92efdc == b) {
            FUN_0032a850(obj, a);
        }
    }
    return 2;
}
