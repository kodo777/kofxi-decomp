#include "symbols.h"

/* bullet_cmdSetWord42E 0x144330, 32 bytes */
/* desc: Script command that stores its argument, with the top four bits forced on, in the halfword at +0x42e. */
int bullet_cmdSetWord42E(unsigned short *a, char *b)
{
    *(unsigned short *)(b + 0x42e) = *a;
    *(unsigned short *)(b + 0x42e) |= 0xf000;
    return 1;
}
