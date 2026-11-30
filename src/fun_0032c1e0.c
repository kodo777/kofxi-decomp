#include "symbols.h"
extern float rand_gameUnitFloat(void);
extern void *task_getParentWork(int);

/* obj_scriptOpAddParentVarRandom 0x32C1E0, 256 bytes */
/* desc: Script op that adds a random amount scaled by the argument to a parent script variable. */
int obj_scriptOpAddParentVarRandom(unsigned short *a, int b, int c)
{
    unsigned int i = a[0];
    unsigned int n = a[1];
    unsigned short *base = (unsigned short *)task_getParentWork(c);
    base[(unsigned short)i + 289] += n * rand_gameUnitFloat();
    return 2;
}
