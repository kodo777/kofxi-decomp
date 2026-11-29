#include "symbols.h"
extern float FUN_0019f230(void);
extern void *FUN_001559f0(int);

/* obj_scriptOpSubParentVarRandom 0x32C2E0, 256 bytes */
/* desc: Script op that subtracts a random amount scaled by the argument from a parent script variable. */
int obj_scriptOpSubParentVarRandom(unsigned short *a, int b, int c)
{
    unsigned int i = a[0];
    unsigned int n = a[1];
    unsigned short *base = (unsigned short *)FUN_001559f0(c);
    base[(unsigned short)i + 289] -= n * FUN_0019f230();
    return 2;
}
