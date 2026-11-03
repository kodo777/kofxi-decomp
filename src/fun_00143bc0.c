#include "symbols.h"

/* FUN_00143bc0 0x143BC0, 32 bytes */
int FUN_00143bc0(unsigned short *a, char *b)
{
    *(unsigned int *)(b + 0x410) |= 4;
    *(unsigned short *)(b + 0x418) = *a;
    return 1;
}
