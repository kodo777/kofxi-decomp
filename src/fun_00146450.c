#include "symbols.h"

extern int FUN_00143850(char *p, unsigned short v);

/* FUN_00146450 0x146450, 64 bytes */
int FUN_00146450(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    if (*(unsigned char *)(b + 1520) <= a[1]) {
        FUN_00143850(b, v);
    }
    return 2;
}
