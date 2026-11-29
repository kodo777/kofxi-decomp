#include "symbols.h"

/* bullet_cmdClearBits39F 0x146430, 32 bytes */
/* desc: Script command that clears the given bits in the byte at +0x39F. */
int bullet_cmdClearBits39F(unsigned char *a, unsigned char *b)
{
    b[0x39f] &= ~*a;
    return 1;
}
