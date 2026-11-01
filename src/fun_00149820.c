#include "symbols.h"

extern int FUN_00189fe0(int a);

/* FUN_00149820 0x149820, 64 bytes */
int FUN_00149820(unsigned short *a, char *b)
{
    unsigned short *p = (unsigned short *)(FUN_00189fe0(*(int *)(b + 220)) + 1160);
    *p |= *a;
    return 1;
}
