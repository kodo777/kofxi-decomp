#include "symbols.h"

extern char *FUN_00189ec0(int v);

/* FUN_001473e0 0x1473E0, 64 bytes */
int FUN_001473e0(unsigned short *a, char *b)
{
    char *p = FUN_00189ec0(*(int *)(b + 220));
    *(unsigned short *)(p + 32) |= *a;
    return 1;
}
