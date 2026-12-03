#include "symbols.h"

/* result_cmdSetByte45 0x17AE60, 16 bytes */
/* desc: Script command that stores its operand into the object's byte at 0x45. */
short *result_cmdSetByte45(short *a, char *b)
{
    b[0x45] = a[1];
    return a + 2;
}
