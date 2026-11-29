#include "symbols.h"
extern float rand_unitFloat(void);

/* bullet_cmdSubVarRandom 0x148890, 256 bytes */
/* desc: Script command that subtracts a random amount from a script variable. */
int bullet_cmdSubVarRandom(unsigned short *a, unsigned short *b)
{
    unsigned int i = a[0];
    unsigned int n = a[1];
    b[(unsigned short)i + 0x203] -= n * rand_unitFloat();
    return 2;
}
