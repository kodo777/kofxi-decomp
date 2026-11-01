#include "symbols.h"

extern int FUN_00143850(char *p, unsigned short v);

/* FUN_00144e10 0x144E10, 64 bytes */
int FUN_00144e10(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    if (!(*(int *)(b + 24) > (int)(a[1] << 16))) {
        FUN_00143850(b, v);
    }
    return 2;
}
