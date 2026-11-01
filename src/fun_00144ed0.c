#include "symbols.h"

extern int FUN_00143850(char *p, unsigned short v);

/* FUN_00144ed0 0x144ED0, 64 bytes */
int FUN_00144ed0(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    if (!(*(int *)(b + 28) < (int)(a[1] << 16))) {
        FUN_00143850(b, v);
    }
    return 2;
}
