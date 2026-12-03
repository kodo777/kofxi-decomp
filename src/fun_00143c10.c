#include "symbols.h"

/* stage_cmdSetSideFlag 0x143C10, 80 bytes */
/* desc: Callback that sets the stage side flag for the side taken from an actor's id bits and returns 1. */
int stage_cmdSetSideFlag(unsigned char *a, int *b)
{
    stage_setSideFlag(((unsigned)b[55] & 0xC) >> 2, *a);
    return 1;
}

/* desc: Script command that arms conditional branch bit 0x10, tested against the owner's flags, with its target value. */
int bullet_cmdSetOwnerBranch10(unsigned short *a, int *b)
{
    b[260] |= 0x10;
    *(short *)((char *)b + 1052) = *a;
    return 1;
}
