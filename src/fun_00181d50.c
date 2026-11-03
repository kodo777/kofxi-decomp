#include "symbols.h"

/* FUN_00181d50 0x181D50, 64 bytes */
int FUN_00181d50(char *obj)
{
    char *p;
    *(unsigned int *)(obj + 0x530) |= 0x20000;
    p = *(char **)(obj + 0x51c);
    if (p == 0) {
        return 1;
    }
    return (*(unsigned int *)(p + 0x498) & 0x20) != 0;
}
