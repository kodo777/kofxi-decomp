#include "symbols.h"

/* FUN_00321f90 0x321F90, 80 bytes */
char *FUN_00321f90(int a, int b)
{
    unsigned short t = FUN_00321f70(b);
    return &g_1dcc410[(t + a) * 20];
}
