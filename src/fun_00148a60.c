#include "symbols.h"
extern float rand_unitFloat(void);
extern void *task_getParentWork(int);

/* bullet_cmdAddParentVarRandom 0x148A60, 256 bytes */
/* desc: Script command that adds a random amount to a script variable of the parent task's object. */
int bullet_cmdAddParentVarRandom(unsigned short *a, int b, int c)
{
    unsigned int i = a[0];
    unsigned int n = a[1];
    unsigned short *base = (unsigned short *)task_getParentWork(c);
    base[(unsigned short)i + 515] += n * rand_unitFloat();
    return 2;
}
