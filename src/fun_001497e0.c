#include "symbols.h"

extern int FUN_00189fe0(int a);

/* bullet_cmdSetOwnerBits486 0x1497E0, 64 bytes */
/* desc: Script command that sets the given bits in the owner's halfword at +0x486. */
int bullet_cmdSetOwnerBits486(unsigned short *a, char *b)
{
    unsigned short *p = (unsigned short *)(FUN_00189fe0(*(int *)(b + 220)) + 1158);
    *p |= *a;
    return 1;
}
