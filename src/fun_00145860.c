#include "symbols.h"

extern void FUN_0018b580(char *p);

/* FUN_00145860 0x145860, 48 bytes */
int FUN_00145860(int a0, unsigned char *p)
{
    if (p[0x438] & 2) {
        FUN_0018b580((char *)p);
    }
    return 0;
}
