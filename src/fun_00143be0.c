#include "symbols.h"

/* bullet_cmdSetBranch08 0x143BE0, 32 bytes */
/* desc: Script command that arms conditional branch bit 0x08 with its target value. */
int bullet_cmdSetBranch08(unsigned short *a, char *b)
{
    *(unsigned int *)(b + 0x410) |= 8;
    *(unsigned short *)(b + 0x41a) = *a;
    return 1;
}
