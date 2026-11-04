#include "symbols.h"

extern int FUN_00143850(char *p, unsigned short v);

/* FUN_00144550 0x144550, 64 bytes */
int FUN_00144550(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    if ((unsigned char)b[641] & a[1]) {
        FUN_00143850(b, v);
    }
    return 2;
}
