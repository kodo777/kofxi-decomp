#include "symbols.h"

extern int obj_scriptRequest(char *obj, unsigned short v);

/* FUN_0032b1d0 0x32B1D0, 64 bytes */
int FUN_0032b1d0(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    if (!(*(int *)(b + 0x10) < (a[1] << 16))) {
        obj_scriptRequest(b, v);
    }
    return 2;
}
