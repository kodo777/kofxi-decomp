#include "symbols.h"

/* bullet_cmdSetFlag270Bit80000 0x147660, 32 bytes */
/* desc: Script command that sets flag 0x80000 at +0x270. */
int bullet_cmdSetFlag270Bit80000(void *a, char *b)
{
    *(unsigned int *)(b + 0x270) |= 0x80000;
    return 0;
}
