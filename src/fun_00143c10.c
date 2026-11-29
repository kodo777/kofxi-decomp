#include "symbols.h"

/* FUN_00143c10 0x143C10, 80 bytes */
int FUN_00143c10(unsigned char *a, int *b)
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
