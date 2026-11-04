#include "symbols.h"

extern int FUN_001601a0(char *p);

/* FUN_00181d10 0x181D10, 48 bytes */
short FUN_00181d10(char *p)
{
    char *q = *(char **)(p + 0x51c);
    if (q != 0) {
        return FUN_001601a0(q + 0x268);
    }
    return 1;
}
