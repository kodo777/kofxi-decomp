#include "symbols.h"

/* result_cmdSetByteC0 0x17AE70, 16 bytes */
/* desc: Script command that stores its operand into the object's byte at 0xC0. */
short *result_cmdSetByteC0(short *a, char *b)
{
    b[0xC0] = a[1];
    return a + 2;
}
