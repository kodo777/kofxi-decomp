#include "symbols.h"

/* FUN_0018b570 0x18B570, 16 bytes */
int FUN_0018b570(char *p)
{
    return (*(unsigned int *)(p + 0x498) & 1) != 0;
}
