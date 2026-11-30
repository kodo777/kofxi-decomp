#include "symbols.h"
extern float rand_gameUnitFloat(void);

/* obj_scriptOpAddVarRandom 0x32BF10, 256 bytes */
/* desc: Script op that adds a random amount scaled by the argument to an object script variable. */
int obj_scriptOpAddVarRandom(unsigned short *a, unsigned short *b)
{
    unsigned int i = a[0];
    unsigned int n = a[1];
    b[(unsigned short)i + 289] += n * rand_gameUnitFloat();
    return 2;
}
