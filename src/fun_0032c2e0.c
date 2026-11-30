#include "symbols.h"
extern float rand_gameUnitFloat(void);
extern void *task_getParentWork(int);

/* obj_scriptOpSubParentVarRandom 0x32C2E0, 256 bytes */
/* desc: Script op that subtracts a random amount scaled by the argument from a parent script variable. */
int obj_scriptOpSubParentVarRandom(unsigned short *a, int b, int c)
{
    unsigned int i = a[0];
    unsigned int n = a[1];
    unsigned short *base = (unsigned short *)task_getParentWork(c);
    base[(unsigned short)i + 289] -= n * rand_gameUnitFloat();
    return 2;
}
