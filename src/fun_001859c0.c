#include "symbols.h"

/* FUN_001859c0 0x1859C0, 32 bytes */
int FUN_001859c0(char *p)
{
    return ((*(unsigned int *)(p + 0x498) & 0x2A8000) != 0) ^ 1;
}
