#include "symbols.h"

/* result_cmdNop 0x17AB10, 16 bytes */
/* desc: Returns its argument unchanged, apparently a script command that does nothing and does not advance. */
int result_cmdNop(int a)
{
    return a;
}
