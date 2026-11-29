#include "symbols.h"

/* result_cmdSkip 0x17AE80, 16 bytes */
/* desc: Script command that does nothing but advance past itself. */
char *result_cmdSkip(char *a)
{
    return a + 4;
}
