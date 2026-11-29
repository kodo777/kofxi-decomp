#include "symbols.h"

/* bullet_cmdSetHomingOffset 0x145E30, 32 bytes */
/* desc: Script command that sets the x and y offset added to the homing target point. */
int bullet_cmdSetHomingOffset(unsigned short *a, char *b)
{
    *(unsigned short *)(b + 132) = a[0];
    *(unsigned short *)(b + 134) = a[1];
    return 2;
}
