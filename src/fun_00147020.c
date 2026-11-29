#include "symbols.h"

/* bullet_cmdSetOwnerBranch80 0x147020, 32 bytes */
/* desc: Script command that enables owner-conditional branch 0x80 and stores its target at +0x422. */
int bullet_cmdSetOwnerBranch80(unsigned short *a, char *b)
{
    *(int *)(b + 0x410) |= 0x80;
    *(unsigned short *)(b + 0x422) = *a;
    return 1;
}
