#include "symbols.h"

/* bullet_cmdSetBranch200 0x1491C0, 32 bytes */
/* desc: Script command that arms conditional branch bit 0x200 with its target value. */
int bullet_cmdSetBranch200(unsigned short *a, char *b)
{
    *(unsigned int *)(b + 0x410) |= 0x200;
    *(unsigned short *)(b + 0x426) = *a;
    return 1;
}
