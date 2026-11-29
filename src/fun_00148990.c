#include "symbols.h"
extern float rand_unitFloat(void);
extern unsigned short *FUN_001559f0(int);

/* bullet_cmdSetParentVarRandom 0x148990, 208 bytes */
/* desc: Script command that sets a script variable of the parent task's object to a random value. */
int bullet_cmdSetParentVarRandom(unsigned short *a, int b, int c)
{
    unsigned int i = a[0];
    unsigned int n = a[1];
    unsigned short *q = FUN_001559f0(c);
    q[(unsigned short)i + 0x203] = n * rand_unitFloat();
    return 2;
}
