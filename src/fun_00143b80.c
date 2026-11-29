#include "symbols.h"

/* bullet_cmdSetBranch01 0x143B80, 32 bytes */
/* desc: Script command that arms conditional branch bit 0x01 with its target value. */
int bullet_cmdSetBranch01(unsigned short *a, char *b)
{
    *(unsigned int *)(b + 0x410) |= 1;
    *(unsigned short *)(b + 0x414) = *a;
    return 1;
}
