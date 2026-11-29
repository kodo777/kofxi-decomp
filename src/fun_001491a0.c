#include "symbols.h"

/* bullet_cmdSetBranch400 0x1491A0, 32 bytes */
/* desc: Script command that arms conditional branch bit 0x400 with its target value. */
int bullet_cmdSetBranch400(unsigned short *a, char *b)
{
    *(unsigned int *)(b + 0x410) |= 0x400;
    *(unsigned short *)(b + 0x428) = *a;
    return 1;
}
