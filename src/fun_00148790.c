#include "symbols.h"
extern float rand_unitFloat(void);

/* bullet_cmdAddVarRandom 0x148790, 256 bytes */
/* desc: Script command that adds a random amount to a script variable. */
int bullet_cmdAddVarRandom(unsigned short *a, unsigned short *b)
{
    unsigned int i = a[0];
    unsigned int n = a[1];
    b[(unsigned short)i + 515] += n * rand_unitFloat();
    return 2;
}
