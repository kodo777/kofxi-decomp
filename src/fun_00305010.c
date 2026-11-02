#include "symbols.h"

extern void FUN_003036f0(int *);

/* FUN_00305010 0x305010, 80 bytes */
int FUN_00305010(int *p, int a1, int a2)
{
    FUN_003036f0(p);
    p[1] = a1;
    p[0] = a2;
    return 0;
}
