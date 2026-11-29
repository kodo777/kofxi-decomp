#include "symbols.h"

/* bullet_cmdSetVar 0x1452B0, 32 bytes */
/* desc: Script command that sets a script variable in the halfword array at +0x406. */
int bullet_cmdSetVar(unsigned short *a, char *b)
{
    ((unsigned short *)(b + 0x406))[a[0]] = a[1];
    return 2;
}
