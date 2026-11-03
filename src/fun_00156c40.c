#include "symbols.h"

/* FUN_00156c40 0x156C40, 16 bytes */
int FUN_00156c40(unsigned char *a, char *b)
{
    *(short *)(b + 0x266) = *a;
    return 2;
}
