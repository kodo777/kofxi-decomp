#include "symbols.h"

/* FUN_001486b0 0x1486B0, 32 bytes */
int FUN_001486b0(unsigned short *a, char *b)
{
    *(unsigned int *)(b + 0x410) |= 0x100;
    *(unsigned short *)(b + 0x424) = *a;
    return 1;
}
