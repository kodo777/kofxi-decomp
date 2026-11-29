#include "symbols.h"

/* bullet_cmdSetBranch02 0x143BA0, 32 bytes */
/* desc: Script command that arms conditional branch bit 0x02 with its target value. */
int bullet_cmdSetBranch02(unsigned short *a, char *b)
{
    *(unsigned int *)(b + 0x410) |= 2;
    *(unsigned short *)(b + 0x416) = *a;
    return 1;
}
