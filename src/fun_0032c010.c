#include "symbols.h"
extern float FUN_0019f230(void);

/* obj_scriptOpSubVarRandom 0x32C010, 256 bytes */
/* desc: Script op that subtracts a random amount scaled by the argument from an object script variable. */
int obj_scriptOpSubVarRandom(unsigned short *a, unsigned short *b)
{
    unsigned int i = a[0];
    unsigned int n = a[1];
    b[(unsigned short)i + 289] -= n * FUN_0019f230();
    return 2;
}
