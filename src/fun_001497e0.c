#include "symbols.h"

extern int FUN_00189fe0(int a);

/* FUN_001497e0 0x1497E0, 64 bytes */
int FUN_001497e0(unsigned short *a, char *b)
{
    unsigned short *p = (unsigned short *)(FUN_00189fe0(*(int *)(b + 220)) + 1158);
    *p |= *a;
    return 1;
}
