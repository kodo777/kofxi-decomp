#include "symbols.h"

/* result_cmdSetByte44 0x17AE50, 16 bytes */
/* desc: Script command that stores its operand into the object's byte at 0x44. */
short *result_cmdSetByte44(short *a, char *b)
{
    b[0x44] = a[1];
    return a + 2;
}
