#include "symbols.h"

extern int FUN_001635f0(unsigned a, unsigned char b);
extern int FUN_00189fe0(int a);

/* FUN_00142270 0x142270, 80 bytes */
int FUN_00142270(int obj)
{
    unsigned a = *(unsigned *)(obj + 220);
    if (a & 0x1e00000) {
        return *(int *)(FUN_001635f0(a, *(unsigned char *)(obj + 1521)) + 16);
    }
    return FUN_00189fe0(a);
}
