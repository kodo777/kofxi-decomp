#include "symbols.h"

extern char *FUN_00189ec0(int v);

/* FUN_00147420 0x147420, 64 bytes */
int FUN_00147420(unsigned short *a, char *b)
{
    char *p = FUN_00189ec0(*(int *)(b + 220));
    *(unsigned short *)(p + 34) |= *a;
    return 1;
}
