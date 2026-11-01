#include "symbols.h"

extern int FUN_00143880(void *a0, int idx);

/* FUN_00144350 0x144350, 64 bytes */
int FUN_00144350(unsigned short *a0, unsigned char *a1)
{
    if (a1[1080] & 2) {
        FUN_00143880(a1, *a0);
    }
    return 1;
}
