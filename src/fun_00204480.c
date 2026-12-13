#include "symbols.h"

/* FUN_00204480 0x204480, 16 bytes */
extern void FUN_0020b8e0(int a0, int a1, unsigned short *p);

void FUN_00204480(int a0, int a1, unsigned short *p)
{
    FUN_0020b8e0(a0, a1 + 16, p);
}
