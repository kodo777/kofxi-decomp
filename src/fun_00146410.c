#include "symbols.h"

/* bullet_cmdSetBits39F 0x146410, 32 bytes */
/* desc: Script command that sets the given bits in the byte at +0x39F. */
int bullet_cmdSetBits39F(unsigned char *a, unsigned char *b)
{
    int t = *a;
    b[0x39f] |= t;
    return 1;
}
