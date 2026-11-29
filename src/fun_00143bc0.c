#include "symbols.h"

/* bullet_cmdSetBranch04 0x143BC0, 32 bytes */
/* desc: Script command that arms conditional branch bit 0x04 with its target value. */
int bullet_cmdSetBranch04(unsigned short *a, char *b)
{
    *(unsigned int *)(b + 0x410) |= 4;
    *(unsigned short *)(b + 0x418) = *a;
    return 1;
}
