#include "symbols.h"

extern int FUN_00143850(char *p, unsigned short v);

/* FUN_00144910 0x144910, 64 bytes */
int FUN_00144910(unsigned short *a, char *b)
{
    unsigned short t = a[0];
    if (*(unsigned short *)(b + 0x400) >= a[1]) {
        FUN_00143850(b, t);
    }
    return 2;
}
