#include "symbols.h"

extern int FUN_00143880(void *a0, int idx);

/* FUN_001474d0 0x1474D0, 64 bytes */
int FUN_001474d0(unsigned short *a, unsigned char *b)
{
    if (b[1080] & 2) {
        FUN_00143880(b, *a);
    }
    return 1;
}
