#include "symbols.h"

extern int obj_scriptRequest(char *obj, unsigned short v);

/* FUN_0032b250 0x32B250, 64 bytes */
int FUN_0032b250(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    if (*(int *)(b + 0x14) >= (a[1] << 16)) {
        obj_scriptRequest(b, v);
    }
    return 2;
}
