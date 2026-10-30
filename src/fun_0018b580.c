#include "symbols.h"

/* FUN_0018b580 0x18B580, 32 bytes */
void FUN_0018b580(char *p)
{
    *(unsigned char *)(p + 0x8c) ^= 2;
    *(int *)(p + 0x48c) &= ~1;
}
