#include "symbols.h"

/* FUN_00166ba0 0x166BA0, 32 bytes */
int FUN_00166ba0(char *p)
{
    return (*(unsigned int *)(p + 1172) & 0x08000000) != 0;
}
