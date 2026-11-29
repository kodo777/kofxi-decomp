#include "symbols.h"

/* bullet_cmdClearFlag490Bit1 0x1475A0, 32 bytes */
/* desc: Script command that clears bit 1 of the flags at +0x490. */
int bullet_cmdClearFlag490Bit1(void *a, char *b)
{
    *(unsigned int *)(b + 0x490) &= ~1;
    return 0;
}
