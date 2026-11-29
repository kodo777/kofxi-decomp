#include "symbols.h"

/* bullet_cmdSetBranch100 0x1486B0, 32 bytes */
/* desc: Script command that arms conditional branch bit 0x100 with its target value. */
int bullet_cmdSetBranch100(unsigned short *a, char *b)
{
    *(unsigned int *)(b + 0x410) |= 0x100;
    *(unsigned short *)(b + 0x424) = *a;
    return 1;
}
