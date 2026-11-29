#include "symbols.h"

/* result_cmdHalt 0x17AAF0, 32 bytes */
/* desc: Script command that keeps the script pointer on itself and yields, so the script stays there. */
int result_cmdHalt(int a, int *b)
{
    b[3] = a;
    b[46] |= 4;
    return a;
}
