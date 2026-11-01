#include "symbols.h"

extern void FUN_0017e980(unsigned char *p);
extern void FUN_00180070(unsigned char *p);

/* FUN_0017ec50 0x17EC50, 64 bytes */
void FUN_0017ec50(unsigned char *p)
{
    FUN_0017e980(p);
    FUN_00180070(p);
    p[0x8c] &= 0x3f;
}
