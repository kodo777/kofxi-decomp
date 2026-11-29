#include "symbols.h"

/* bullet_cmdSetOwnerBranch40 0x147000, 32 bytes */
/* desc: Script command that enables owner-conditional branch 0x40 and stores its target at +0x420. */
int bullet_cmdSetOwnerBranch40(unsigned short *a, char *b)
{
    *(int *)(b + 0x410) |= 0x40;
    *(unsigned short *)(b + 0x420) = *a;
    return 1;
}
